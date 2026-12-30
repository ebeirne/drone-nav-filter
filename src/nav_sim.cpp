// Monte Carlo campaign runner. Each run is fully determined by (base seed, run index),
// so any failure can be replayed exactly, regardless of thread count.
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <thread>
#include "eskf.hpp"
using namespace nav;
using std::string;
using std::vector;

struct Seq {
  vector<double> t, gt_t;
  vector<V3> w, a, gt_p, gt_v;
  vector<Q4> gt_q;
};

static vector<vector<double>> csv(const string& path) {
  std::ifstream f(path);
  if (!f) { std::cerr << "cannot open " << path << "\n"; std::exit(2); }
  vector<vector<double>> rows;
  string line;
  while (std::getline(f, line)) {
    if (line.empty() || line[0] == '#') continue;
    vector<double> r;
    std::stringstream ss(line);
    string c;
    while (std::getline(ss, c, ',')) r.push_back(std::strtod(c.c_str(), nullptr));
    rows.push_back(r);
  }
  return rows;
}

static Seq load(const string& dir) {
  Seq s;
  auto imu = csv(dir + "/mav0/imu0/data.csv");
  auto gt = csv(dir + "/mav0/state_groundtruth_estimate0/data.csv");
  for (auto& r : gt) {
    s.gt_t.push_back(r[0] * 1e-9);
    s.gt_p.push_back({r[1], r[2], r[3]});
    s.gt_q.push_back({r[4], r[5], r[6], r[7]});
    s.gt_v.push_back({r[8], r[9], r[10]});
  }
  for (auto& r : imu) {
    double t = r[0] * 1e-9;
    if (t < s.gt_t.front() || t > s.gt_t.back()) continue;
    s.t.push_back(t);
    s.w.push_back({r[1], r[2], r[3]});
    s.a.push_back({r[4], r[5], r[6]});
  }
  return s;
}

enum Kind { NOMINAL, DROPOUT, OUTLIER, OFFSET, DRIFT, DELAY, IMU_BIAS, IMU_GAP, COMBINED, KINDS };
static const char* NAMES[] = {"nominal", "dropout", "outlier", "offset", "drift",
                              "delay", "imu_bias", "imu_gap", "combined"};

struct Fault {
  int kind = NOMINAL;
  double t0 = 0, dur = 0;
  bool dropout = false, outlier = false, offset = false, drift = false, delay = false, bias = false, gap = false;
  double p_out = 0, mag_lo = 1, mag_hi = 20, delay_s = 0, rate = 0, sigma = 0.05, drop_dur = 0, bias_t0 = 0;
  V3 off, dir, dba, dbg;
};

static V3 unit(std::mt19937_64& g) {
  std::normal_distribution<double> n;
  V3 v{n(g), n(g), n(g)};
  return (1.0 / norm(v)) * v;
}

static Fault sample(int kind, double T, std::mt19937_64& g) {
  auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(g); };
  Fault f;
  f.kind = kind;
  f.t0 = U(0.2, 0.7) * T;
  f.sigma = U(0.02, 0.08);
  switch (kind) {
    case DROPOUT: f.dropout = true; f.dur = U(0.5, 5); f.drop_dur = f.dur; break;
    case OUTLIER: f.outlier = true; f.dur = U(5, 30); f.p_out = U(0.05, 0.5); break;
    case OFFSET: f.offset = true; f.dur = U(3, 20); f.off = U(1, 5) * unit(g); break;
    case DRIFT: f.drift = true; f.dur = U(3, 15); f.rate = U(0.05, 0.5); f.dir = unit(g); break;
    case DELAY: f.delay = true; f.dur = U(5, 20); f.delay_s = U(0.05, 0.5); break;
    case IMU_BIAS:
      f.bias = true; f.bias_t0 = f.t0;
      f.dba = U(0.05, 0.5) * unit(g); f.dbg = U(0.005, 0.05) * unit(g);
      break;
    case IMU_GAP: f.gap = true; f.dur = U(0.05, 1); break;
    case COMBINED:
      f.dropout = f.outlier = f.bias = true;
      f.dur = U(10, 25); f.drop_dur = U(0.5, 3); f.p_out = U(0.05, 0.3); f.bias_t0 = f.t0;
      f.dba = U(0.05, 0.3) * unit(g); f.dbg = U(0.005, 0.03) * unit(g);
      break;
  }
  return f;
}

struct Result {
  double rmse = 0, p95 = 0, maxe = 0, finale = 0, recover = 0, nees = 0, silent = 0, flagged_s = 0;
  int rejected = 0, false_rej = 0, missed = 0, diverged = 0;
};

static Result run(const Seq& s, const Fault& f, const Params& cfg, std::mt19937_64& g, std::ostream* trace) {
  std::normal_distribution<double> n;
  Eskf e(cfg);
  // Realistic startup: imperfect pose, unknown biases, time to converge before scoring.
  e.p = s.gt_p[0] + 0.05 * V3{n(g), n(g), n(g)};
  e.v = s.gt_v[0] + 0.05 * V3{n(g), n(g), n(g)};
  e.q = normalized(mul(s.gt_q[0], exp_map(0.02 * V3{n(g), n(g), n(g)})));
  for (int i = 0; i < 3; i++) {
    e.P[6 + i][6 + i] = 0.02 * 0.02;
    e.P[9 + i][9 + i] = 0.5 * 0.5;
    e.P[12 + i][12 + i] = 0.1 * 0.1;
  }
  bool started = false;
  Result r;
  vector<double> errs;
  double fault_end = f.t0 + f.dur;
  double t_start = s.t[0], settle = t_start + 15.0, last_bad = -1, sum2 = 0, neesum = 0, silent_run = 0;
  size_t gi = 0, dg = 0;
  int cnt = 0;
  auto interp = [&](double t, size_t& i) {
    while (i + 1 < s.gt_t.size() && s.gt_t[i + 1] < t) i++;
    size_t j = std::min(i + 1, s.gt_t.size() - 1);
    double d = s.gt_t[j] - s.gt_t[i];
    double a = d > 0 ? std::clamp((t - s.gt_t[i]) / d, 0.0, 1.0) : 0;
    return s.gt_p[i] + a * (s.gt_p[j] - s.gt_p[i]);
  };
  size_t vi = 0;
  auto interp_v = [&](double t) {  // trace only
    while (vi + 1 < s.gt_t.size() && s.gt_t[vi + 1] < t) vi++;
    return s.gt_v[vi];
  };
  double prev = s.t[0];
  for (size_t i = 1; i < s.t.size(); i++) {
    double t = s.t[i], rel = t - t_start;
    bool in = rel >= f.t0 && rel < f.t0 + f.dur;
    if (f.gap && in) continue;
    V3 w = s.w[i], a = s.a[i];
    if (f.bias && rel >= f.bias_t0) { a = a + f.dba; w = w + f.dbg; }
    e.predict(w, a, t - prev);
    prev = t;
    V3 late = f.delay ? interp(t - f.delay_s, dg) : V3{};  // tracked every step so it never freezes
    if (++cnt % 10 == 0) {
      bool dropped = f.dropout && rel >= f.t0 && rel < f.t0 + f.drop_dur;
      if (!dropped) {
        V3 truth_at = (f.delay && in) ? late : interp(t, gi);
        V3 z = truth_at + f.sigma * V3{n(g), n(g), n(g)};
        bool bad = false;
        if (f.outlier && in && std::uniform_real_distribution<double>(0, 1)(g) < f.p_out) {
          z = z + std::uniform_real_distribution<double>(f.mag_lo, f.mag_hi)(g) * unit(g);
          bad = true;
        }
        if (f.offset && in) { z = z + f.off; bad = true; }
        if (f.drift && in) { z = z + (f.rate * (rel - f.t0)) * f.dir; bad = true; }
        Fix fx = e.update(z);
        if (fx == Fix::Rejected) { r.rejected++; if (!bad) r.false_rej++; }
        else if (bad) r.missed++;
      }
    }
    V3 tp = interp(t, gi);
    V3 err = e.p - tp;
    double en = norm(err);
    if (!e.finite()) { r.diverged = 1; r.maxe = 1e9; break; }
    if (t < settle) continue;
    if (!started) { e.startup_done(); started = true; }
    errs.push_back(en);
    sum2 += en * en;
    neesum += e.nees_position(err);
    r.maxe = std::max(r.maxe, en);
    if (en > 0.5 && rel > fault_end) last_bad = rel;
    if (e.status() != Status::Healthy) r.flagged_s += 0.005;
    if (en > 1.0 && e.status() == Status::Healthy) {
      silent_run += 0.005;
      r.silent = std::max(r.silent, silent_run);
    } else silent_run = 0;
    if (trace)
      *trace << rel << ',' << r.rejected << ',' << norm(e.v - interp_v(t)) << ',' << e.last_nis() << ',' << e.p.x << ',' << e.p.y << ',' << e.p.z << ',' << tp.x << ',' << tp.y << ',' << tp.z
             << ',' << en << ',' << (int)e.status() << "\n";
  }
  if (errs.empty()) return r;
  r.rmse = std::sqrt(sum2 / errs.size());
  r.nees = neesum / errs.size() / 3;
  r.finale = errs.back();
  std::nth_element(errs.begin(), errs.begin() + errs.size() * 95 / 100, errs.end());
  r.p95 = errs[errs.size() * 95 / 100];
  r.recover = last_bad > 0 ? last_bad - fault_end : 0;
  if (r.maxe > 10) r.diverged = 1;
  return r;
}

static std::mt19937_64 rng(unsigned long long seed, unsigned long long idx, unsigned stream) {
  std::seed_seq q{(unsigned)seed, (unsigned)(seed >> 32), (unsigned)idx, (unsigned)(idx >> 32), stream};
  return std::mt19937_64(q);
}

int main(int argc, char** argv) {
  std::map<string, string> a;
  for (int i = 1; i + 1 < argc; i += 2) a[argv[i]] = argv[i + 1];
  string seqdir = a.count("--seq") ? a["--seq"] : "data/synthetic";
  long runs = a.count("--runs") ? std::stol(a["--runs"]) : 900;
  unsigned long long seed = a.count("--seed") ? std::stoull(a["--seed"]) : 1;
  int threads = a.count("--threads") ? std::stoi(a["--threads"]) : (int)std::thread::hardware_concurrency();
  string out = a.count("--out") ? a["--out"] : "results/campaign.csv";
  Params base;
  if (a.count("--shadow_window")) base.shadow_window_s = std::stod(a["--shadow_window"]);
  if (a.count("--shadow_limit")) base.shadow_limit_m = std::stod(a["--shadow_limit"]);
  if (a.count("--bias_window")) base.bias_test_window = std::stoi(a["--bias_window"]);
  if (a.count("--bias_limit")) base.bias_test_limit = std::stod(a["--bias_limit"]);
  if (a.count("--reacquire_mode")) base.reacquire_mode = std::stoi(a["--reacquire_mode"]);
  if (a.count("--vel_limit")) base.reacquire_vel_limit = std::stod(a["--vel_limit"]);
  if (a.count("--vel_sigma")) base.reacquire_vel_sigma = std::stod(a["--vel_sigma"]);
  if (a.count("--hold")) base.recovering_hold_s = std::stod(a["--hold"]);
  Seq s = load(seqdir);
  double T = s.t.back() - s.t.front();
  std::cerr << "sequence " << seqdir << ": " << s.t.size() << " IMU samples, " << T << " s\n";

  if (a.count("--replay")) {
    long idx = std::stol(a["--replay"]);
    int v = a.count("--variant") ? std::stoi(a["--variant"]) : 1;
    auto gf = rng(seed, idx, 1);
    auto gm = rng(seed, idx, 2);
    Fault f = sample(idx % KINDS, T, gf);
    Params p = base;
    p.gating = v == 1;
    std::ofstream tr(a["--trace"]);
    tr << "t,rej,verr,nis,px,py,pz,tx,ty,tz,err,status\n";
    Result r = run(s, f, p, gm, &tr);
    printf("run %ld %s t0=%.2f dur=%.2f max=%.3f rmse=%.3f silent=%.3f\n", idx, NAMES[f.kind], f.t0, f.dur, r.maxe,
           r.rmse, r.silent);
    return 0;
  }
  vector<Result> res(runs * 2);
  vector<Fault> fs(runs);
  std::atomic<long> next{0};
  auto work = [&] {
    for (long i; (i = next++) < runs;) {
      auto gf = rng(seed, i, 1);
      fs[i] = sample(i % KINDS, T, gf);
      for (int v = 0; v < 2; v++) {  // same fault and noise for both variants: a paired comparison
        auto gm = rng(seed, i, 2);
        Params p = base;
        p.gating = v == 1;
        res[i * 2 + v] = run(s, fs[i], p, gm, nullptr);
      }
    }
  };
  vector<std::thread> pool;
  for (int i = 0; i < threads; i++) pool.emplace_back(work);
  for (auto& t : pool) t.join();
  std::ofstream o(out);
  o << "run,scenario,variant,sigma,t0,dur,rmse,p95,max,final,recover_s,nees,rejected,false_rej,missed,diverged,silent_s,flagged_s\n";
  for (long i = 0; i < runs; i++)
    for (int v = 0; v < 2; v++) {
      auto& r = res[i * 2 + v];
      auto& f = fs[i];
      o << i << ',' << NAMES[f.kind] << ',' << (v ? "protected" : "naive") << ',' << f.sigma << ',' << f.t0 << ','
        << f.dur << ',' << r.rmse << ',' << r.p95 << ',' << r.maxe << ',' << r.finale << ',' << r.recover << ','
        << r.nees << ',' << r.rejected << ',' << r.false_rej << ',' << r.missed << ',' << r.diverged << ','
        << r.silent << ',' << r.flagged_s << "\n";
    }
  return 0;
}
