"""Draws docs/silent_failures.png from the three unseen-flight campaigns: how often each filter was more than
1 m wrong for over half a second while reporting that it was healthy.
Usage: python tools/chart.py"""
import csv
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[1]
INK, SOFT, GRID, BLUE, ORANGE = "#191919", "#666666", "#e4e4e4", "#257de0", "#f47230"
ROWS = [("offset", "Position jumps to a wrong place"), ("combined", "Several faults at once"),
        ("outlier", "Random bad position fixes"), ("drift", "Position slowly drifts away"),
        ("imu_gap", "Motion sensor cuts out"), ("imu_bias", "Motion sensor reads wrong"),
        ("delay", "Position arrives late"), ("dropout", "Position stops arriving"), ("nominal", "No fault")]
plt.rcParams.update({"font.family": ["Segoe UI", "DejaVu Sans"], "font.size": 11})
data = []
for f in sorted((ROOT / "results").glob("unseen_*.csv")):
    data += list(csv.DictReader(open(f)))


def silent(scenario, variant):
    r = [x for x in data if x["scenario"] == scenario and x["variant"] == variant]
    return 100 * sum(float(x["silent_s"]) > 0.5 for x in r) / len(r)


def label(v):
    return "0%" if v == 0 else "under 1%" if v < 1 else f"{v:.0f}%"


fig, ax = plt.subplots(figsize=(9.2, 5.6), dpi=160)
for y, (s, _) in enumerate(ROWS):
    for dy, v, c in ((-0.19, silent(s, "naive"), ORANGE), (0.19, silent(s, "protected"), BLUE)):
        ax.barh(y + dy, v, height=0.33, color=c, zorder=3)
        ax.text(v + 1, y + dy, label(v), va="center", color=INK if v else SOFT, fontsize=9.5)
ax.set_yticks(range(len(ROWS)), [n for _, n in ROWS], color=INK)
ax.invert_yaxis()
ax.set_xlim(0, 108)
ax.set_xticks([0, 25, 50, 75, 100], ["0%", "25%", "50%", "75%", "100%"])
ax.set_xlabel("Runs where the filter was wrong and said it was fine", color=SOFT)
ax.xaxis.grid(True, color=GRID, lw=1)
ax.set_axisbelow(True)
ax.tick_params(length=0, colors=SOFT)
for sp in ax.spines.values():
    sp.set_visible(False)
h = [plt.Rectangle((0, 0), 1, 1, color=ORANGE), plt.Rectangle((0, 0), 1, 1, color=BLUE)]
ax.legend(h, ["Basic filter", "Filter with checks"], loc="lower right", frameon=False, labelcolor=INK)
ax.set_title("The checks catch most faults, but still miss a slow drift", loc="left", color=INK, fontsize=14, fontweight="semibold", pad=26)
ax.text(0, 1.03, "3,000 runs per bar, on three real drone recordings never used for tuning. Position fixes are simulated.",
        transform=ax.transAxes, color=SOFT, fontsize=10.5)
fig.tight_layout()
(ROOT / "docs").mkdir(exist_ok=True)
fig.savefig(ROOT / "docs/silent_failures.png", facecolor="white")
