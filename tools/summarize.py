"""Prints a per-scenario summary of a campaign CSV."""
import csv
import statistics as st
import sys
from collections import defaultdict

rows = list(csv.DictReader(open(sys.argv[1])))
groups = defaultdict(list)
for row in rows:
    groups[(row["scenario"], row["variant"])].append(row)
print(f"{'scenario':10}{'variant':11}{'n':>6}{'rmse':>8}{'p50max':>8}{'worst':>9}{'silent%':>9}{'nees':>8}{'falseRej':>9}{'missed':>8}{'diverged':>9}")
for key, vals in sorted(groups.items()):
    mean = lambda col: st.mean(float(x[col]) for x in vals)
    maxes = [float(x["max"]) for x in vals]
    silent = 100 * sum(float(x["silent_s"]) > 0.5 for x in vals) / len(vals)
    print(f"{key[0]:10}{key[1]:11}{len(vals):6}{mean('rmse'):8.3f}{st.median(maxes):8.3f}{max(maxes):9.2f}{silent:9.1f}{mean('nees'):8.2f}{mean('false_rej'):9.1f}{mean('missed'):8.1f}{mean('diverged'):9.2f}")
