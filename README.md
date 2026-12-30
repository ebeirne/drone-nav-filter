# Drone navigation filter

[![tests](https://github.com/ebeirne/drone-nav-filter/actions/workflows/tests.yml/badge.svg)](https://github.com/ebeirne/drone-nav-filter/actions/workflows/tests.yml)

A drone works out where it is by combining a motion sensor (fast, but drifts) with position fixes such as GPS or a
camera (steady, but sometimes wrong). This is a filter that does that, in C++ with no libraries, and it's built around
one question: **when the position is wrong, does the drone know?**

![How often each filter was wrong and said it was fine](docs/silent_failures.png)

"Wrong and said it was fine" means more than 1 m off for over half a second while reporting healthy.

## Results

Tested on three real drone recordings (EuRoC, Vicon Room 2) that were never used for design or tuning. The motion
sensor data and true positions are real. The position fixes are simulated, so faults could be added to them.

| Across 27,000 runs per filter (24,000 with a fault) | Basic filter | Filter with checks |
|---|---|---|
| Wrong and said it was fine | 45.6% | 4.2% |
| More than 1 m off at some point | 47.3% | 29.6% |

**What still fails:**

- **Slow drift.** If the position source slides away slowly, the filter misses it in 37% of runs. With one position
  source there may be no way to tell. The real fix is a second, independent sensor.
- **Late fixes, missing data and slow drift.** The checks make accuracy worse here than having no checks. When fixes
  arrive late, 88% of runs stay within 1 m, against 99% for the basic filter. When fixes drop out, it's 95.5% against
  97.4%, and on one recording (V2_01) it missed its 95% target with 93.3%. For gaps in the motion sensor it's 59% against
  65%, and it missed the target on all three.
- **False alarms.** 6% of runs with no fault raised an alarm. The target was 1%.
- **Overconfidence.** The real error variance is about twice what the filter reports.
- After a fault, the filter stays flagged for 60 seconds on purpose. That caution explains part of the 4.2%.

Two attempts to fix the late-fix problem failed. They're written up in [TEST_LOG.md](TEST_LOG.md), along with a wrong
"held-out data" claim that was caught and corrected. The rules are in [REQUIREMENTS.md](REQUIREMENTS.md).

## How it works

A 15-state error-state Kalman filter: position, velocity, orientation, and the two motion sensor biases. On top of it
([include/eskf.hpp](include/eskf.hpp)):

1. **Gate.** Rejects a position fix that is too far from what the filter expects (chi-square test on the innovation).
2. **Recovery.** If ten fixes in a row are rejected and they agree with each other, it trusts them again, but stays flagged.
3. **Lean test.** Errors should average out to zero. If they keep leaning one way, something is drifting.
4. **Shadow check.** Compares the filter with two seconds of motion sensor data alone.

## Run it

```bash
pip install -r requirements.txt     # includes a C++ compiler (ziglang)
python -m pytest tests -q           # builds everything, then runs the unit and system tests
```

Any run can be replayed exactly from its seed and number. The tests use a made-up flight in `data/synthetic`.

To repeat the real-data results, download EuRoC Vicon Room 2 from the
[ETH Research Collection](https://doi.org/10.3929/ethz-b-000690084), unpack it to `data/euroc/V2_01_easy` and so on, then:

```bash
./nav_sim.exe --seq data/euroc/V2_01_easy --runs 9000 --seed 20261114 --out results/mine.csv
```

EuRoC data isn't included here because its license doesn't allow it. Please cite Burri et al., "The EuRoC micro aerial
vehicle datasets", IJRR 2016.

## How this was made

Claude Code, an AI coding agent, wrote the code, the tests and the requirements. I (Ethan Beirne) chose the project,
asked for it to be tested with many randomized runs, and approved each next step, including the two fixes that failed.
MIT license.
