"""System tests. Run from the repo root with: python -m pytest tests -q"""
import csv
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).parents[1]
EXE = str(ROOT / "nav_sim.exe")


def build(src, out):
    subprocess.run([sys.executable, "-m", "ziglang", "c++", "-std=c++17", "-O2", "-DNDEBUG",
                    "-Iinclude", src, "-o", out], cwd=ROOT, check=True)


def campaign(tmp, name, runs=90, seed=5, threads=4):
    p = tmp / name
    subprocess.run([EXE, "--seq", "data/synthetic", "--runs", str(runs), "--seed", str(seed),
                    "--threads", str(threads), "--out", str(p)], cwd=ROOT, check=True, capture_output=True)
    return p


@pytest.fixture(scope="module", autouse=True)
def binaries():
    build("src/nav_sim.cpp", "nav_sim.exe")


def test_unit_checks(tmp_path):
    out = str(tmp_path / "t.exe")
    build("tests/test_eskf.cpp", out)
    assert subprocess.run([out]).returncode == 0


def test_same_seed_is_identical_across_thread_counts(tmp_path):
    a = campaign(tmp_path, "a.csv", threads=1).read_bytes()
    b = campaign(tmp_path, "b.csv", threads=8).read_bytes()
    assert a == b


def test_different_seed_changes_results(tmp_path):
    a = campaign(tmp_path, "a.csv", seed=5).read_bytes()
    b = campaign(tmp_path, "b.csv", seed=6).read_bytes()
    assert a != b


def test_any_run_can_be_replayed(tmp_path):
    rows = list(csv.DictReader(open(campaign(tmp_path, "a.csv"))))
    row = next(r for r in rows if r["run"] == "20" and r["variant"] == "protected")
    trace = tmp_path / "t.csv"
    out = subprocess.run([EXE, "--seq", "data/synthetic", "--seed", "5", "--replay", "20", "--variant", "1",
                          "--trace", str(trace)], cwd=ROOT, check=True, capture_output=True, text=True).stdout
    assert f"max={float(row['max']):.3f}" in out


def test_protection_beats_naive_on_outliers(tmp_path):
    rows = list(csv.DictReader(open(campaign(tmp_path, "a.csv"))))
    worst = lambda v: max(float(r["max"]) for r in rows if r["scenario"] == "outlier" and r["variant"] == v)
    assert worst("protected") < 0.5 < worst("naive")


def test_no_scenario_diverges(tmp_path):
    rows = list(csv.DictReader(open(campaign(tmp_path, "a.csv"))))
    assert not [r for r in rows if r["variant"] == "protected" and r["diverged"] == "1"]
