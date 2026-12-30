# Monte Carlo results: EuRoC V2_02_medium, never used in design or tuning: real IMU and truth, simulated position fixes (seed 20261114)

Campaign: `results/unseen_V2_02_medium.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 963 | 96.30% | 94.94 to 97.30% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 815 | 81.50% | 78.97 to 83.78% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 568 | 56.80% | 53.71 to 59.84% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 620 | 62.00% | 58.95 to 64.96% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 955 | 95.50% | 94.03 to 96.62% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.871, target 0.5 to 1.5: **FAIL**

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.5% | 0.0% | 16.25 | 6.14 |
| delay | 0.6% | 0.0% | 1.12 | 2.08 |
| drift | 80.4% | 38.0% | 7.41 | 7.64 |
| dropout | 0.0% | 0.0% | 1.21 | 1.38 |
| imu_bias | 2.1% | 0.0% | 1.41 | 0.84 |
| imu_gap | 36.5% | 0.0% | 12.66 | 4.95 |
| nominal | 0.0% | 0.0% | 0.15 | 0.21 |
| offset | 100.0% | 0.0% | 6.51 | 5.18 |
| outlier | 98.2% | 0.0% | 7.26 | 0.32 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 4.67% |
| 900 | 4.56% |
| 2250 | 4.49% |
| 4500 | 4.42% |
| 9000 | 4.22% |
