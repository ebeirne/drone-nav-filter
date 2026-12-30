# Monte Carlo results: EuRoC V2_01_easy, never used in design or tuning: real IMU and truth, simulated position fixes (seed 20261114)

Campaign: `results/unseen_V2_01_easy.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 933 | 93.30% | 91.58 to 94.69% | 95% | **FAIL** |
| R3 | Outlier max <= 0.5 m | 1000 | 997 | 99.70% | 99.12 to 99.90% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 712 | 71.20% | 68.32 to 73.92% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 644 | 64.40% | 61.38 to 67.31% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 931 | 93.10% | 91.36 to 94.51% | 99% | **FAIL** |

R9: mean nominal position NEES = 2.025, target 0.5 to 1.5: **FAIL**

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.6% | 0.0% | 15.34 | 4.73 |
| delay | 0.0% | 0.0% | 0.40 | 0.57 |
| drift | 80.8% | 35.6% | 7.41 | 7.63 |
| dropout | 0.0% | 0.0% | 2.04 | 4.45 |
| imu_bias | 1.5% | 0.0% | 1.31 | 0.79 |
| imu_gap | 8.4% | 0.0% | 3.60 | 3.94 |
| nominal | 0.0% | 0.0% | 0.32 | 0.57 |
| offset | 100.0% | 0.0% | 6.56 | 5.07 |
| outlier | 98.0% | 0.0% | 7.11 | 0.60 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 4.22% |
| 900 | 3.78% |
| 2250 | 3.91% |
| 4500 | 4.09% |
| 9000 | 3.96% |
