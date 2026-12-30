// 15-state error-state Kalman filter: IMU propagation + 3D position aiding,
// with innovation gating and fault monitoring. No dependencies.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace nav {

struct V3 { double x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(double s, V3 a) { return {s * a.x, s * a.y, s * a.z}; }
inline double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline double norm(V3 a) { return std::sqrt(dot(a, a)); }

struct Q4 { double w = 1, x = 0, y = 0, z = 0; };
inline Q4 mul(Q4 a, Q4 b) {
  return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
          a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
          a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
          a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w};
}
inline Q4 normalized(Q4 q) {
  double n = std::sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
  return {q.w / n, q.x / n, q.y / n, q.z / n};
}
inline Q4 exp_map(V3 t) {
  double a = norm(t);
  double s = a < 1e-9 ? 0.5 : std::sin(a / 2) / a;
  return normalized({std::cos(a / 2), s * t.x, s * t.y, s * t.z});
}
struct R3 { double m[3][3]; };
inline R3 rotmat(Q4 q) {
  double w = q.w, x = q.x, y = q.y, z = q.z;
  return {{{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
           {2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
           {2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}}};
}
inline V3 apply(const R3& r, V3 v) {
  return {r.m[0][0] * v.x + r.m[0][1] * v.y + r.m[0][2] * v.z,
          r.m[1][0] * v.x + r.m[1][1] * v.y + r.m[1][2] * v.z,
          r.m[2][0] * v.x + r.m[2][1] * v.y + r.m[2][2] * v.z};
}
inline bool inv3(const double a[3][3], double o[3][3]) {
  double c00 = a[1][1] * a[2][2] - a[1][2] * a[2][1];
  double c01 = a[1][2] * a[2][0] - a[1][0] * a[2][2];
  double c02 = a[1][0] * a[2][1] - a[1][1] * a[2][0];
  double d = a[0][0] * c00 + a[0][1] * c01 + a[0][2] * c02;
  if (!(std::fabs(d) > 1e-30)) return false;
  o[0][0] = c00 / d;
  o[0][1] = (a[0][2] * a[2][1] - a[0][1] * a[2][2]) / d;
  o[0][2] = (a[0][1] * a[1][2] - a[0][2] * a[1][1]) / d;
  o[1][0] = c01 / d;
  o[1][1] = (a[0][0] * a[2][2] - a[0][2] * a[2][0]) / d;
  o[1][2] = (a[0][2] * a[1][0] - a[0][0] * a[1][2]) / d;
  o[2][0] = c02 / d;
  o[2][1] = (a[0][1] * a[2][0] - a[0][0] * a[2][1]) / d;
  o[2][2] = (a[0][0] * a[1][1] - a[0][1] * a[1][0]) / d;
  return true;
}

enum class Status { Healthy, Coasting, Suspect, Recovering };
enum class Fix { Accepted, Rejected };

struct Params {
  double sigma_acc = 0.01;         // m/s^2/sqrt(Hz)
  double sigma_gyro = 0.0005;      // rad/s/sqrt(Hz)
  double sigma_acc_bias = 0.003;
  double sigma_gyro_bias = 2e-5;
  double sigma_fix = 0.06;         // m
  double gate_nis = 16.27;         // chi-square, 3 dof, 99.9%
  bool gating = true;              // false = naive baseline filter
  int reacquire_count = 10;        // consecutive rejects before re-acquire check
  // 0 position and velocity, 1 position only, 2 off, 3 velocity only when the fit disagrees,
  // 4 position reset, velocity kept but marked uncertain
  int reacquire_mode = 0;
  double reacquire_vel_limit = 1.0;  // m/s between fitted and filter velocity, mode 3
  double reacquire_vel_sigma = 1.0;  // m/s of velocity uncertainty added, mode 4
  double reacquire_inlier_m = 0.3;   // fix must sit this close to the fitted line
  double reacquire_inlier_frac = 0.7;
  int reacquire_window = 20;         // newest rejected fixes considered
  double coast_after_s = 0.5;
  double recovering_hold_s = 60.0;   // with one position source a jump cannot be verified
  double shadow_window_s = 2.0;      // IMU-only cross-check of the aiding source
  double shadow_limit_m = 2.0;
  int bias_test_window = 20;         // fixes averaged by the innovation-mean test
  double bias_test_limit = 60.0;     // chi-square-like statistic, 3 dof
  double gravity = 9.81;
};

class Eskf {
 public:
  static constexpr int N = 15;  // dp 0, dv 3, dth 6, dba 9, dbg 12
  V3 p, v, ba, bg;
  Q4 q;
  double P[N][N];
  Params cfg;

  explicit Eskf(const Params& c) : cfg(c) {
    for (auto& r : P) for (auto& e : r) e = 0;
    double d[N] = {1e-4, 1e-4, 1e-4, 1e-2, 1e-2, 1e-2, 1e-3, 1e-3, 1e-3,
                   1e-2, 1e-2, 1e-2, 1e-4, 1e-4, 1e-4};
    for (int i = 0; i < N; i++) P[i][i] = d[i];
  }

  void predict(V3 w_m, V3 a_m, double dt) {
    R3 R = rotmat(q);
    V3 a_b = a_m - ba, w_b = w_m - bg;
    V3 a_w = apply(R, a_b);
    a_w.z -= cfg.gravity;
    p = p + dt * v + (0.5 * dt * dt) * a_w;
    v = v + dt * a_w;
    q = normalized(mul(q, exp_map(dt * w_b)));

    // F = I + Fc dt
    double F[N][N] = {};
    for (int i = 0; i < N; i++) F[i][i] = 1;
    for (int i = 0; i < 3; i++) F[i][3 + i] = dt;
    double sk[3][3] = {{0, -a_b.z, a_b.y}, {a_b.z, 0, -a_b.x}, {-a_b.y, a_b.x, 0}};
    for (int i = 0; i < 3; i++)
      for (int j = 0; j < 3; j++) {
        double s = 0;
        for (int k = 0; k < 3; k++) s += R.m[i][k] * sk[k][j];
        F[3 + i][6 + j] = -s * dt;
        F[3 + i][9 + j] = -R.m[i][j] * dt;
      }
    double sw[3][3] = {{0, -w_b.z, w_b.y}, {w_b.z, 0, -w_b.x}, {-w_b.y, w_b.x, 0}};
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) F[6 + i][6 + j] -= sw[i][j] * dt;
      F[6 + i][12 + i] = -dt;
    }
    double T[N][N], Pn[N][N];
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) {
        double s = 0;
        for (int k = 0; k < N; k++) s += F[i][k] * P[k][j];
        T[i][j] = s;
      }
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) {
        double s = 0;
        for (int k = 0; k < N; k++) s += T[i][k] * F[j][k];
        Pn[i][j] = s;
      }
    double qv[4] = {cfg.sigma_acc * cfg.sigma_acc * dt, cfg.sigma_gyro * cfg.sigma_gyro * dt,
                    cfg.sigma_acc_bias * cfg.sigma_acc_bias * dt,
                    cfg.sigma_gyro_bias * cfg.sigma_gyro_bias * dt};
    for (int b = 0; b < 4; b++)
      for (int i = 0; i < 3; i++) Pn[3 + 3 * b + i][3 + 3 * b + i] += qv[b];
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) P[i][j] = 0.5 * (Pn[i][j] + Pn[j][i]);
    time_ += dt;
    if (cfg.gating) run_shadow(w_m, a_m, dt);
    update_status();
  }

  Fix update(V3 z) {
    V3 y = z - p;
    double r = cfg.sigma_fix * cfg.sigma_fix;
    double S[3][3], Si[3][3];
    for (int i = 0; i < 3; i++)
      for (int j = 0; j < 3; j++) S[i][j] = P[i][j] + (i == j ? r : 0);
    if (!inv3(S, Si)) return Fix::Rejected;  // never use an uninitialized inverse
    double yv[3] = {y.x, y.y, y.z}, nis = 0;
    for (int i = 0; i < 3; i++)
      for (int j = 0; j < 3; j++) nis += yv[i] * Si[i][j] * yv[j];
    last_nis_ = nis;
    if (cfg.gating && nis > cfg.gate_nis) {
      rejected_.push_back({time_, z});
      if ((int)rejected_.size() > cfg.reacquire_window) rejected_.erase(rejected_.begin());
      if (++consecutive_rejects_ >= cfg.reacquire_count) try_reacquire();
      update_status();
      return Fix::Rejected;
    }
    if (cfg.gating) run_bias_test(y, Si);
    double K[N][3];
    for (int i = 0; i < N; i++)
      for (int j = 0; j < 3; j++) {
        double s = 0;
        for (int k = 0; k < 3; k++) s += P[i][k] * Si[k][j];
        K[i][j] = s;
      }
    double dx[N];
    for (int i = 0; i < N; i++) dx[i] = K[i][0] * yv[0] + K[i][1] * yv[1] + K[i][2] * yv[2];
    // Joseph form keeps P positive semi-definite.
    double A[N][N], B[N][N], C[N][N];
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) A[i][j] = (i == j ? 1 : 0) - (j < 3 ? K[i][j] : 0);
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) {
        double s = 0;
        for (int k = 0; k < N; k++) s += A[i][k] * P[k][j];
        B[i][j] = s;
      }
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) {
        double s = 0;
        for (int k = 0; k < N; k++) s += B[i][k] * A[j][k];
        C[i][j] = s + r * (K[i][0] * K[j][0] + K[i][1] * K[j][1] + K[i][2] * K[j][2]);
      }
    for (int i = 0; i < N; i++)
      for (int j = 0; j < N; j++) P[i][j] = 0.5 * (C[i][j] + C[j][i]);
    p = p + V3{dx[0], dx[1], dx[2]};
    v = v + V3{dx[3], dx[4], dx[5]};
    q = normalized(mul(q, exp_map({dx[6], dx[7], dx[8]})));
    ba = ba + V3{dx[9], dx[10], dx[11]};
    bg = bg + V3{dx[12], dx[13], dx[14]};
    consecutive_rejects_ = 0;
    rejected_.clear();
    last_accept_ = time_;
    update_status();
    return Fix::Accepted;
  }

  void startup_done() {  // monitor alarms from the convergence period do not carry over
    recovering_until_ = -1;
    update_status();
  }
  Status status() const { return status_; }
  double last_nis() const { return last_nis_; }
  double nees_position(V3 err) const {
    double a[3][3], o[3][3];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) a[i][j] = P[i][j];
    if (!inv3(a, o)) return 1e9;
    double e[3] = {err.x, err.y, err.z}, s = 0;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) s += e[i] * o[i][j] * e[j];
    return s;
  }
  bool finite() const {
    return std::isfinite(p.x + p.y + p.z + v.x + v.y + v.z + q.w + q.x + q.y + q.z);
  }

 private:
  struct Sample { double t; V3 z; };
  static double median(std::vector<double> v) {
    std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
    return v[v.size() / 2];
  }
  // Rejected fixes come from a moving vehicle, so test them against a line, not a point.
  // Theil-Sen fit: tolerates up to about 29% outliers mixed into the window.
  void try_reacquire() {
    if (cfg.reacquire_mode == 2) return;
    int n = (int)rejected_.size();
    double t_ref = rejected_.back().t, slope[3], icpt[3];
    auto axis = [](const V3& z, int a) { return a == 0 ? z.x : a == 1 ? z.y : z.z; };
    for (int a = 0; a < 3; a++) {
      std::vector<double> s, c;
      for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
          double d = rejected_[j].t - rejected_[i].t;
          if (d > 1e-6) s.push_back((axis(rejected_[j].z, a) - axis(rejected_[i].z, a)) / d);
        }
      if (s.empty()) return;
      slope[a] = median(s);
      for (auto& r : rejected_) c.push_back(axis(r.z, a) - slope[a] * (r.t - t_ref));
      icpt[a] = median(c);
    }
    int inliers = 0;
    double tm = 0, sxx = 0;
    for (auto& r : rejected_) tm += r.t / n;
    for (auto& r : rejected_) {
      double d = r.t - t_ref;
      V3 fit{icpt[0] + slope[0] * d, icpt[1] + slope[1] * d, icpt[2] + slope[2] * d};
      if (norm(r.z - fit) < cfg.reacquire_inlier_m) inliers++;
      sxx += (r.t - tm) * (r.t - tm);
    }
    if (inliers < cfg.reacquire_inlier_frac * n || sxx <= 0) return;
    p = {icpt[0], icpt[1], icpt[2]};
    double var = cfg.sigma_fix * cfg.sigma_fix;
    V3 fit_v{slope[0], slope[1], slope[2]};
    bool keep_v = cfg.reacquire_mode == 1 ||
                  (cfg.reacquire_mode == 3 && norm(fit_v - v) <= cfg.reacquire_vel_limit);
    if (cfg.reacquire_mode == 4) {
      // Velocity is not overwritten: the fit is stale in dynamic flight. It is marked uncertain so
      // the next accepted fixes can correct it.
      for (int i = 0; i < N; i++)
        for (int j = 0; j < 3; j++) P[i][j] = P[j][i] = 0;
      double vs = cfg.reacquire_vel_sigma * cfg.reacquire_vel_sigma;
      for (int i = 0; i < 3; i++) {
        P[i][i] = var;
        P[3 + i][3 + i] += vs;
        P[6 + i][6 + i] += 1e-3;
        P[9 + i][9 + i] += 1e-2;
        P[12 + i][12 + i] += 1e-4;
      }
    } else if (keep_v) {
      for (int i = 0; i < N; i++)
        for (int j = 0; j < 3; j++) P[i][j] = P[j][i] = 0;
      for (int i = 0; i < 3; i++) P[i][i] = var;
    } else {
      v = fit_v;
      for (int i = 0; i < N; i++)
        for (int j = 0; j < 6; j++) P[i][j] = P[j][i] = 0;
      for (int i = 0; i < 3; i++) {
        P[i][i] = var;
        P[3 + i][3 + i] = 4 * var / sxx;
        P[6 + i][6 + i] += 1e-3;
        P[9 + i][9 + i] += 1e-2;
        P[12 + i][12 + i] += 1e-4;
      }
    }
    consecutive_rejects_ = 0;
    rejected_.clear();
    last_accept_ = time_;
    recovering_until_ = time_ + cfg.recovering_hold_s;
    snap_shadow();
  }
  void snap_shadow() {
    sp_ = p; sv_ = v; sq_ = q; sba_ = ba; sbg_ = bg;
    shadow_start_ = time_;
  }
  // Dead-reckons from a recent filter state on the IMU alone. A slow ramp in the aiding
  // source passes the innovation gate, but it pulls the filter away from this reference.
  void run_shadow(V3 w_m, V3 a_m, double dt) {
    if (shadow_start_ < 0) { snap_shadow(); return; }
    V3 a_w = apply(rotmat(sq_), a_m - sba_);
    a_w.z -= cfg.gravity;
    sp_ = sp_ + dt * sv_ + (0.5 * dt * dt) * a_w;
    sv_ = sv_ + dt * a_w;
    sq_ = normalized(mul(sq_, exp_map(dt * (w_m - sbg_))));
    if (time_ - shadow_start_ >= cfg.shadow_window_s) {
      snap_shadow();
    } else if (norm(sp_ - p) > cfg.shadow_limit_m && time_ - last_accept_ < cfg.coast_after_s) {
      recovering_until_ = time_ + cfg.recovering_hold_s;
      monitor_trips_++;
      snap_shadow();
    }
  }
  // Healthy innovations average to zero. A ramp in the aiding source leans them one way.
  void run_bias_test(V3 y, const double Si[3][3]) {
    ybuf_.push_back(y);
    if ((int)ybuf_.size() < cfg.bias_test_window) return;
    V3 m;
    double n = ybuf_.size();
    for (auto& e : ybuf_) m = m + (1.0 / n) * e;
    double mv[3] = {m.x, m.y, m.z}, stat = 0;
    for (int i = 0; i < 3; i++)
      for (int j = 0; j < 3; j++) stat += n * mv[i] * Si[i][j] * mv[j];
    ybuf_.clear();
    if (stat > cfg.bias_test_limit) {
      recovering_until_ = time_ + cfg.recovering_hold_s;
      monitor_trips_++;
    }
  }
  void update_status() {
    if (consecutive_rejects_ >= 3) status_ = Status::Suspect;
    else if (time_ < recovering_until_) status_ = Status::Recovering;
    else if (time_ - last_accept_ > cfg.coast_after_s) status_ = Status::Coasting;
    else status_ = Status::Healthy;
  }
  double time_ = 0, last_accept_ = 0, recovering_until_ = -1, last_nis_ = 0;
  int consecutive_rejects_ = 0;
  Status status_ = Status::Healthy;
  std::vector<Sample> rejected_;
  std::vector<V3> ybuf_;
  V3 sp_, sv_, sba_, sbg_;
  Q4 sq_;
  double shadow_start_ = -1;
  int monitor_trips_ = 0;
};

}  // namespace nav
