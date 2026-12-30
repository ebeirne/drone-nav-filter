# Monte Carlo results: EuRoC V2_03_difficult, never used in design or tuning: real IMU and truth, simulated position fixes (seed 20261114)

Campaign: `results/unseen_V2_03_difficult.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 969 | 96.90% | 95.63 to 97.81% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 823 | 82.30% | 79.81 to 84.54% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 489 | 48.90% | 45.81 to 52.00% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 614 | 61.40% | 58.34 to 64.37% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 938 | 93.80% | 92.13 to 95.13% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.953, target 0.5 to 1.5: **FAIL**

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 99.1% | 0.0% | 16.07 | 2.93 |
| delay | 0.5% | 0.0% | 1.14 | 2.21 |
| drift | 80.2% | 38.6% | 7.43 | 7.66 |
| dropout | 0.0% | 0.0% | 2.24 | 2.65 |
| imu_bias | 1.5% | 0.0% | 1.33 | 0.89 |
| imu_gap | 46.5% | 0.0% | 10.97 | 5.05 |
| nominal | 0.0% | 0.0% | 0.25 | 0.67 |
| offset | 100.0% | 0.0% | 6.48 | 5.08 |
| outlier | 98.5% | 0.0% | 7.35 | 0.37 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 5.33% |
| 900 | 4.67% |
| 2250 | 4.31% |
| 4500 | 4.47% |
| 9000 | 4.29% |
