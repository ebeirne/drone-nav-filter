// Unit tests. Each one guards behavior that a real bug or a past failure depended on.
#include <cstdio>
#include "eskf.hpp"
using namespace nav;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static const V3 HOVER{0, 0, 9.81};

static void step(Eskf& e, double seconds, V3 start, V3 vel, double& t, double fix_offset = 0) {
  int n = (int)(seconds * 200);
  for (int i = 0; i < n; i++) {
    e.predict({}, HOVER, 0.005);
    t += 0.005;
    if (i % 10 == 9) e.update(start + t * vel + V3{fix_offset, 0, 0});
  }
}

int main() {
  {  // quaternion identity and rotation
    Q4 q = exp_map({0, 0, 1.5707963267948966});
    V3 r = apply(rotmat(q), {1, 0, 0});
    CHECK(std::fabs(r.y - 1) < 1e-9 && std::fabs(r.x) < 1e-9);
    Q4 u = mul(q, {q.w, -q.x, -q.y, -q.z});
    CHECK(std::fabs(u.w - 1) < 1e-12);
  }
  {  // hovering with perfect fixes stays put and P stays symmetric
    Params c;
    Eskf e(c);
    double t = 0;
    step(e, 10, {}, {}, t);
    CHECK(norm(e.p) < 1e-6);
    double asym = 0;
    for (int i = 0; i < 15; i++)
      for (int j = 0; j < 15; j++) asym = std::max(asym, std::fabs(e.P[i][j] - e.P[j][i]));
    CHECK(asym < 1e-12);
    for (int i = 0; i < 15; i++) CHECK(e.P[i][i] >= 0);
    CHECK(e.status() == Status::Healthy);
  }
  {  // one wild fix is rejected and does not move the estimate
    Params c;
    Eskf e(c);
    double t = 0;
    step(e, 5, {}, {}, t);
    CHECK(e.update({20, 0, 0}) == Fix::Rejected);
    CHECK(norm(e.p) < 1e-3);
  }
  {  // gating off accepts the same wild fix: proves these tests can detect a broken gate
    Params c;
    c.gating = false;
    Eskf e(c);
    double t = 0;
    step(e, 5, {}, {}, t);
    CHECK(e.update({20, 0, 0}) == Fix::Accepted);
    CHECK(norm(e.p) > 1);
  }
  {  // regression, bug 1: rejected fixes from a MOVING vehicle must still allow re-acquisition
    Params c;
    Eskf e(c);
    double t = 0;
    e.v = {3, 0, 0};
    step(e, 3, {}, {3, 0, 0}, t);
    int n = 0;
    for (; n < 60; n++) {  // source jumps 5 m while moving at 3 m/s
      for (int i = 0; i < 10; i++) {
        e.predict({}, HOVER, 0.005);
        t += 0.005;
      }
      e.update(V3{3 * t + 5, 0, 0});
      if (std::fabs(e.p.x - (3 * t + 5)) < 0.3) break;
    }
    CHECK(n < 60);
    CHECK(std::fabs(e.v.x - 3) < 0.5);
  }
  {  // regression, bug 2: after a jump the filter must not report Healthy
    Params c;
    Eskf e(c);
    double t = 0;
    step(e, 3, {}, {}, t);
    step(e, 5, {}, {}, t, 3.0);
    CHECK(std::fabs(e.p.x - 3) < 0.3);
    CHECK(e.status() != Status::Healthy);
  }
  {  // regression, bug 3: a slow ramp must trip the innovation-mean test on its own
    Params c;
    c.shadow_limit_m = 1e9;  // isolate the test from the IMU cross-check
    c.gate_nis = 1e9;        // and from the innovation gate
    Eskf e(c);
    double t = 0;
    step(e, 3, {}, {}, t);
    for (int i = 0; i < 1200 && e.status() == Status::Healthy; i++) {
      e.predict({}, HOVER, 0.005);
      t += 0.005;
      if (i % 10 == 9) e.update({0.5 * (i * 0.005), 0, 0});
    }
    CHECK(e.status() != Status::Healthy);
  }
  printf(fails ? "%d checks failed\n" : "all unit checks passed\n", fails);
  return fails != 0;
}
