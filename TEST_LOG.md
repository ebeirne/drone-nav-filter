# Test log

Two notes for readers. "Panel review" below means a set of AI-simulated reviewers that was asked to find
objections. No real engineer has reviewed this project. And files named `heldout_*` are misnamed: those
flights influenced the design, as explained under "Corrections". The clean test is `results/unseen_*`.

Current headline results are the held-out EuRoC campaigns at the end of this log. In them, IMU
data and truth come from real flights, but position fixes are simulated from truth. Nothing here
is a flight test. Sections below appear in the order the work happened, so early numbers are
superseded; those campaigns are kept in `results/superseded/`.

## Bug 1: gated filter locked itself out

- **Found by:** 90-run smoke test. In imu_bias runs the protected filter reached 241 m error
  and in combined runs 319 m, while the naive filter stayed under 7 m.
- **Likely cause:** Fixes from a moving vehicle were tested against a single point, so normal
  motion looked like inconsistency. Re-acquisition failed and the filter kept coasting. The fix
  fits a line, recovering position and velocity. The cause was inferred from code review; the
  fix removed the divergence, but the failing runs were not traced step by step.
- **Regression test:** moving-vehicle block in `tests/test_eskf.cpp`.

## Bug 2: reported HEALTHY after snapping to a bad source

- **Found by:** Same smoke test. Silent failures in 10 of 10 offset runs.
- **Fix:** After any jump the filter holds a non-healthy status for 60 s. With a single position
  source, a jump cannot be independently verified.
- **Limit:** The 60 s value is longer than the longest injected offset (20 s). A longer real
  fault would become silent again when the hold expires.

## Bug 3: slow drift passes the gate

- **Found by:** Same smoke test. Silent failures in 9 of 10 drift runs.
- **First fix, rejected:** An IMU-only reference. The sweep showed no good setting: at 1% false
  alarms or fewer, it still missed about 68 to 71% of drift cases.
- **Second fix, kept:** A test for innovations that lean consistently one way. Window 20, limit
  25 gave 0 false alarms in 100 development runs and 14% missed drift. It runs alongside the IMU
  reference, which stays at window 2 s, limit 1.0 m.

## False pass caught: R8 looked solved when it was not

After bugs 1 to 3 were first fixed, silent failures fell sharply, but 94 of 100 fault-free runs
raised a false alarm. A filter that always flags itself passes R8 for the wrong reason. R10 was
added to close that loophole before any final campaign.

## Invalid sweep

One sweep printed identical rows because a failed `cd` skipped the code patch. It was discarded
and rerun. The second tuning stage should have been compared on a held-out seed too; only the
final campaign uses one.

## First synthetic campaign (superseded)

9,000 protected runs on seed 20261107. That CSV was later replaced, so these figures survive only
in this log. Current synthetic results are in `results/final_synthetic.md`, seed 20261110.

| Requirement | Result |
|---|---|
| R4, delay max error <= 1.0 m | **FAIL**, 50.7% against a 95% target |
| R8 for drift, no silent failure | **FAIL**, 85.5% against a 99% target |
| All others | PASS |

R10 passed narrowly: 99.10% against 99%, with a 95% interval of 98.30 to 99.53%, so the data
cannot show it truly meets the target.

## Mutation check of the regression tests

Each fixed bug was put back on purpose to confirm a test fails. Bugs 1 and 2 and a disabled gate
were caught immediately. Bug 3 was NOT caught at first: other logic tripped before the detector,
so the test proved nothing. It was rewritten to isolate the detector, and now fails when the
detector is off. Isolating it also measured its limit: in a noise-free hover test it catches
ramps of 0.4 m/s and above, and misses 0.3 m/s and below within 8 s.

## Known limitations

- Delay: the filter does not estimate time offset. Errors are flagged, not corrected.
- Drift: a slow ramp below the test threshold remains undetectable with one position source.
  Worst error in the final campaign was 7.61 m. The real fix is a second independent source.
- The monitor reports faults but cannot say which source is at fault.
- Position fixes are simulated in every scenario, standing in for vision or VIO.

## Defect found by panel review

`update()` ignored the return value of `inv3`, leaving `Si` uninitialized if inversion failed. It now rejects that fix. The final campaign was rerun with the same seed and its CSV is byte-identical, so no published number changed. The failure path itself has no dedicated test yet.

## Still open from panel review

- Every run reuses one 120 s trajectory and one IMU noise record. Only faults and position-fix noise vary.
- Every run starts from true state.
- No requirement limits time spent flagged. Mean flagged time was 35.6 s per run.

## Real EuRoC data: the monitor did not transfer

Source: EuRoC MAV dataset, Vicon Room 1, ETH Research Collection, license In Copyright with
non-commercial use permitted. The data is not redistributed in this repository. Cite Burri et al.,
IJRR 2016.

- **Startup changed for real data.** The real IMU has large biases, so the filter now starts with
  a perturbed pose and unknown biases, then gets 15 s to converge before faults or scoring. This
  also closed the panel objection about starting from true state.
- **First run, settings frozen from synthetic tuning (27,000 runs, 3 flights):** silent failures
  45% to 1.2%, but R10 collapsed: 30 to 37% of fault-free runs raised false alarms, against under
  1% on synthetic data. Since flagged filters cannot go silent, much of that 1.2% was not real.
- **IMU gaps:** R6 passed on synthetic data and failed on all real flights.
- **Retune:** on V1_01_easy only, 900 runs per setting, 15 settings. The innovation-mean test
  caused nearly all false alarms. Limit 60 and shadow limit 2.0 m were frozen.

## Final score on V1_02 and V1_03

V1_02_medium and V1_03_difficult, seed 20261110, 9,000 runs per filter per flight.
These flights are not truly held out: see the corrections below.

| Measure | Naive | Protected |
|---|---|---|
| Silent failures | 8,266 of 18,000 (45.9%) | 768 of 18,000 (4.3%) |
| Runs with error over 1 m | 47.8% | 33.4% |
| Mean flagged time per run | 0.4 s | 32.3 s |

All 768 remaining silent failures are drift runs.

| Requirement | V1_02_medium | V1_03_difficult | Target |
|---|---|---|---|
| R4, delay accuracy | **FAIL** 69.5% | **FAIL** 44.4% | 95% |
| R6, IMU gap accuracy | **FAIL** 64.5% | **FAIL** 45.9% | 95% |
| R8, drift silent failure | **FAIL** 62.1% | **FAIL** 61.1% | 99% |
| R10, false alarms | **FAIL** 94.9% | **FAIL** 98.1% | 99% |

All other requirements passed. Tuning stopped here.

## Corrections from the second panel review

- **Holdout claim was wrong.** V1_02 and V1_03 were scored with the pre-retune settings before the
  retune, so those results were visible while tuning. The sweep used only V1_01, but the decision to
  retune came from seeing all three flights. Do not call these flights held out. File names and
  `tools/sweep3.py` still use that word and should be read with this correction.
- **The protected filter is less accurate than the naive one on delay and IMU gaps.** Runs within
  1 m on delay: V1_02 96.9% naive, 69.5% protected; V1_03 100.0% naive, 44.4% protected. On IMU gaps:
  V1_02 68.1% and 64.5%; V1_03 51.7% and 45.9%. The earlier limitation note blamed the lack of a time
  offset estimate, but the naive filter has none either, so that cannot be the whole cause. The
  delay case has since been traced: see the trace section below. The IMU-gap case has not.
- **Post-hold behavior is mostly unobserved.** The 60 s hold outlasts the recording in 83.1% of V1_02
  and 54.3% of V1_03 fault runs.
- **The 0.4 m/s drift detection limit predates the retune** and has not been re-measured.
- **The earlier panel report** quotes synthetic numbers from a CSV that has since been replaced.

## Trace: why the protected filter loses to the naive one on delay

Method: replayed the two widest-gap delay runs from V1_03 for both filters, with added trace
fields. Across all 1,000 delay runs on that flight, protected was worse in 840, and every one of
its 59.7 mean rejections per run was logged as a false rejection, because delayed fixes are not
marked as bad in the scoring.

**Timeline, run 5792.** Velocity error stayed near 0.02 m/s while early delayed fixes were
rejected. At the 10th consecutive rejection, recovery fired and velocity error jumped to 0.98 m/s.
It then grew past 5 m/s over further recovery cycles. The naive filter stayed near 0.5 m/s or below.

**Cause.** Recovery replaces velocity with a line fit over about 0.5 s of fixes and clears the
correlations between position, velocity, and the other states. A delayed fix does not mean velocity
is wrong, so this replaces a good estimate with a worse one.

**Experiment.** 2,700 runs per flight per mode, seed 7. Defaults were not changed. Runs within limit:

| Flight | Measure | Current | Position-only recovery | Recovery off | Naive |
|---|---|---|---|---|---|
| V1_02 | Delay | 69.7% | 92.3% | 35.0% | 98.0% |
| V1_03 | Delay | 44.3% | 88.0% | 37.3% | 100.0% |
| V1_02 | IMU bias | 100.0% | 10.3% | 7.0% | 97.0% |
| V1_03 | IMU bias | 100.0% | 11.0% | 8.3% | 98.7% |
| V1_03 | Divergences, all scenarios | 0 | 667 | 1,299 | 11 |

**Conclusion.** The velocity reset explains most of the delay loss. It is also what stops divergence
under an IMU bias, so simply removing it is wrong. The same action helps when velocity is wrong and
hurts when it is right, and the filter does not currently tell those cases apart.

**Not explained.** Position-only recovery still trails the naive filter on delay, so gating likely
accounts for the rest. That was not tested separately. The IMU-gap loss was not traced.

**Candidate fix, not built.** Reset velocity only when the fitted velocity disagrees with the filter
by more than its noise can explain. Scoring it fairly needs flights not yet seen, because V1_01,
V1_02, and V1_03 have all now informed this design. Vicon Room 2 or Machine Hall would serve.

This experiment used all three flights, so it further contaminates V1_02 and V1_03. No score changed.

## Fix attempts after the trace: both failed

Tuned on V1_01, V1_02, and V1_03 only, seed 8, 1,800 runs per setting. Full tables are in
`results/sweep_mode3.txt` and `results/sweep_mode4.txt`.

- **Mode 3, reset velocity only when the fit disagrees.** No threshold worked. Delay accuracy rose
  only at 2.5 to 4 m/s, and by then IMU-bias accuracy had fallen from about 100% to under 10%.
- **Mode 4, keep velocity but mark it uncertain.** Delay accuracy on V1_03 stayed at 43 to 44%,
  about the same as the current design (42%), and divergences appeared.

**Revised explanation.** The harm is not overwriting velocity. It is letting delayed fixes steer
velocity at all. In dynamic flight a delayed track runs behind true motion, and the line fit
averages over its window too, so the information is stale by roughly 1 to 2 m/s. That is about the
size of the error a real IMU bias causes. With one position source and no time-offset estimate, a
lagging sensor and a biased IMU look alike. Separating them would need an independent second
sensor or explicit delay estimation, not a recovery tweak. This is a hypothesis consistent with
the data; it was not proven.

The modes stay in the code for reproducibility. The default is unchanged (mode 0).

## Clean test on unseen flights

Vicon Room 2 (V2_01_easy, V2_02_medium, V2_03_difficult) was downloaded after the design was frozen
and extracted only after both fix attempts were rejected. Nothing about the design or tuning used
these flights. Seed 20261114, 9,000 runs per filter per flight. See `results/unseen_*.md`.

| Measure | Naive | Protected |
|---|---|---|
| Silent failures | 12,299 of 27,000 (45.6%) | 1,122 of 27,000 (4.2%) |
| Runs with error over 1 m | 47.3% | 29.6% |

| Requirement | V2_01 | V2_02 | V2_03 |
|---|---|---|---|
| R2, dropout | **FAIL** 93.3% | PASS | PASS |
| R4, delay | PASS | **FAIL** 81.5% | **FAIL** 82.3% |
| R6, IMU gap | **FAIL** 71.2% | **FAIL** 56.8% | **FAIL** 48.9% |
| R8, drift silent failure | **FAIL** 64.4% | **FAIL** 62.0% | **FAIL** 61.4% |
| R9, consistency (NEES) | **FAIL** 2.03 | **FAIL** 1.87 | **FAIL** 1.95 |
| R10, false alarms | **FAIL** 93.1% | **FAIL** 95.5% | **FAIL** 93.8% |

New on unseen data: R9 fails on every flight. A NEES near 2 means the filter reports about half the
error variance it really has, so it is overconfident. It passed on V1 (1.30 and 1.47), so the
process noise tuned there does not transfer. R1, R3, R5, and R7 passed everywhere.

This is the result to quote. Earlier V1 numbers were informed by design decisions.
