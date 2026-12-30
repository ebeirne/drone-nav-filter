"""Scores a campaign against REQUIREMENTS.md, with 95% Wilson intervals."""
import csv
import math
import sys
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

path, label, out = sys.argv[1], sys.argv[2], sys.argv[3]
rows = list(csv.DictReader(open(path)))
P = [r for r in rows if r["variant"] == "protected"]
N = [r for r in rows if r["variant"] == "naive"]


def sc(d, s):
    return [r for r in d if r["scenario"] == s]


def f(r, c):
    return float(r[c])


def wilson(k, n):
    z = 1.96
    p = k / n
    d = 1 + z * z / n
    c = (p + z * z / (2 * n)) / d
    h = z * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n)) / d
    return max(0, c - h), min(1, c + h)


L = [f"# Monte Carlo results: {label}", "", f"Campaign: `{path}`, {len(P)} runs per filter.", "",
     "| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |", "|---|---|---|---|---|---|---|---|"]


def line(i, text, vals, target):
    n = len(vals)
    k = sum(vals)
    lo, hi = wilson(k, n)
    ok = k / n >= target
    L.append(f"| {i} | {text} | {n} | {k} | {100*k/n:.2f}% | {100*lo:.2f} to {100*hi:.2f}% | {100*target:g}% | {'PASS' if ok else '**FAIL**'} |")


line("R1", "Nominal RMSE <= 0.10 m", [f(r, "rmse") <= .1 for r in sc(P, "nominal")], .99)
line("R2", "Dropout max <= 1.0 m", [f(r, "max") <= 1 for r in sc(P, "dropout")], .95)
line("R3", "Outlier max <= 0.5 m", [f(r, "max") <= .5 for r in sc(P, "outlier")], .99)
line("R4", "Delay max <= 1.0 m", [f(r, "max") <= 1 for r in sc(P, "delay")], .95)
line("R5", "IMU bias max <= 1.0 m", [f(r, "max") <= 1 for r in sc(P, "imu_bias")], .95)
line("R6", "IMU gap max <= 1.0 m", [f(r, "max") <= 1 for r in sc(P, "imu_gap")], .95)
line("R7", "No divergence, all scenarios", [r["diverged"] == "0" for r in P], 1.0)
names = sorted({r["scenario"] for r in P})
for s in names:
    line("R8", f"No silent failure: {s}", [f(r, "silent_s") <= .5 for r in sc(P, s)], .99)
line("R10", "Nominal: no false alarm", [f(r, "flagged_s") == 0 for r in sc(P, "nominal")], .99)
nees = sum(f(r, "nees") for r in sc(P, "nominal")) / len(sc(P, "nominal"))
L += ["", f"R9: mean nominal position NEES = {nees:.3f}, target 0.5 to 1.5: {'PASS' if .5 <= nees <= 1.5 else '**FAIL**'}", "",
      "## Paired comparison with the naive filter (same faults, same noise)", "",
      "| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |",
      "|---|---|---|---|---|"]


def silent_pct(d, s):
    return 100 * sum(f(r, "silent_s") > .5 for r in sc(d, s)) / len(sc(d, s))


for s in names:
    L.append(f"| {s} | {silent_pct(N, s):.1f}% | {silent_pct(P, s):.1f}% | {max(f(r, 'max') for r in sc(N, s)):.2f} | {max(f(r, 'max') for r in sc(P, s)):.2f} |")
L += ["", "## Convergence of the silent-failure rate", "", "| Runs used | Rate |", "|---|---|"]
for n in (450, 900, 2250, 4500, 9000):
    if n <= len(P):
        L.append(f"| {n} | {100*sum(f(r, 'silent_s') > .5 for r in P[:n])/n:.2f}% |")
Path(out + ".md").write_text("\n".join(L) + "\n")

fig, ax = plt.subplots(figsize=(10, 4.5))
y = list(range(len(names)))
style = dict(widths=.33, vert=False, showfliers=True, flierprops={"markersize": 2}, patch_artist=True)
ax.boxplot([[max(f(r, "max"), 1e-3) for r in sc(N, s)] for s in names], positions=[i - .2 for i in y],
           boxprops={"facecolor": "#c9c9c9"}, **style)
ax.boxplot([[max(f(r, "max"), 1e-3) for r in sc(P, s)] for s in names], positions=[i + .2 for i in y],
           boxprops={"facecolor": "#4c78a8"}, **style)
ax.set_yticks(y)
ax.set_yticklabels(names)
ax.set_xscale("log")
ax.axvline(1, color="k", ls="--", lw=1)
ax.set_xlabel("Max position error per run (m). Gray: naive. Blue: protected. Dashed: 1 m.")
ax.set_title(label)
fig.tight_layout()
fig.savefig(out + ".png", dpi=130)
print("\n".join(L))
