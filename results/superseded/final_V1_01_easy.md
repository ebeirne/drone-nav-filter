# Monte Carlo results: EuRoC V1_01_easy: real IMU and truth, simulated position fixes (seed 20261108)

Campaign: `results/final_V1_01_easy.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 994 | 99.40% | 98.70 to 99.72% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 996 | 99.60% | 98.98 to 99.84% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 821 | 82.10% | 79.60 to 84.35% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 884 | 88.40% | 86.27 to 90.24% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 698 | 69.80% | 66.88 to 72.57% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.222, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.9% | 0.0% | 14.85 | 4.33 |
| delay | 0.0% | 0.0% | 0.53 | 0.81 |
| drift | 80.3% | 11.6% | 7.22 | 7.44 |
| dropout | 0.0% | 0.0% | 2.52 | 3.54 |
| imu_bias | 4.7% | 0.0% | 1.43 | 0.92 |
| imu_gap | 5.8% | 0.0% | 2.94 | 3.92 |
| nominal | 0.0% | 0.0% | 0.27 | 0.51 |
| offset | 100.0% | 0.0% | 6.44 | 5.07 |
| outlier | 98.7% | 0.0% | 7.10 | 4.31 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 1.33% |
| 900 | 1.56% |
| 2250 | 1.20% |
| 4500 | 1.11% |
| 9000 | 1.29% |
