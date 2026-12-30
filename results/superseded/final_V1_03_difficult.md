# Monte Carlo results: EuRoC V1_03_difficult: real IMU and truth, simulated position fixes (seed 20261108)

Campaign: `results/final_V1_03_difficult.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 962 | 96.20% | 94.83 to 97.22% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 998 | 99.80% | 99.27 to 99.95% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 432 | 43.20% | 40.16 to 46.29% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 477 | 47.70% | 44.62 to 50.80% | 95% | **FAIL** |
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
| R10 | Nominal: no false alarm | 1000 | 645 | 64.50% | 61.48 to 67.41% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.459, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.4% | 0.0% | 17.46 | 8.54 |
| delay | 0.0% | 0.0% | 0.84 | 3.30 |
| drift | 80.1% | 10.5% | 7.25 | 7.51 |
| dropout | 0.0% | 0.0% | 2.17 | 3.24 |
| imu_bias | 0.5% | 0.0% | 1.21 | 0.96 |
| imu_gap | 42.1% | 0.0% | 15.18 | 6.75 |
| nominal | 0.0% | 0.0% | 0.19 | 0.60 |
| offset | 100.0% | 0.0% | 6.65 | 5.12 |
| outlier | 98.3% | 0.0% | 7.35 | 4.24 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 1.33% |
| 900 | 1.67% |
| 2250 | 1.11% |
| 4500 | 1.13% |
| 9000 | 1.17% |
