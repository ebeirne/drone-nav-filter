# Monte Carlo results: EuRoC V1_02_medium: real IMU and truth, simulated position fixes (seed 20261108)

Campaign: `results/final_V1_02_medium.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 957 | 95.70% | 94.26 to 96.79% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 993 | 99.30% | 98.56 to 99.66% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 695 | 69.50% | 66.58 to 72.27% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 655 | 65.50% | 62.50 to 68.38% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 895 | 89.50% | 87.45 to 91.25% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 634 | 63.40% | 60.37 to 66.33% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.293, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.6% | 0.0% | 15.57 | 7.72 |
| delay | 0.5% | 0.0% | 1.14 | 2.56 |
| drift | 80.3% | 10.5% | 7.25 | 7.45 |
| dropout | 0.0% | 0.0% | 3.22 | 4.01 |
| imu_bias | 1.0% | 0.0% | 1.20 | 0.93 |
| imu_gap | 25.8% | 0.0% | 10.57 | 5.27 |
| nominal | 0.0% | 0.0% | 0.25 | 0.64 |
| offset | 100.0% | 0.0% | 6.58 | 5.07 |
| outlier | 97.9% | 0.0% | 7.40 | 5.14 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 1.33% |
| 900 | 1.67% |
| 2250 | 1.24% |
| 4500 | 1.09% |
| 9000 | 1.17% |
