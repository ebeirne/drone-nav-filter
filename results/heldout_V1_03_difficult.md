# Monte Carlo results: EuRoC V1_03_difficult held out: real IMU and truth, simulated position fixes (seed 20261110)

Campaign: `results/heldout_V1_03_difficult.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 972 | 97.20% | 95.98 to 98.06% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 999 | 99.90% | 99.44 to 99.98% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 444 | 44.40% | 41.35 to 47.50% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 459 | 45.90% | 42.83 to 49.00% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 611 | 61.10% | 58.04 to 64.07% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 981 | 98.10% | 97.05 to 98.78% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.468, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 99.3% | 0.0% | 14.91 | 5.79 |
| delay | 0.0% | 0.0% | 0.87 | 3.19 |
| drift | 80.7% | 38.9% | 7.47 | 7.71 |
| dropout | 0.0% | 0.0% | 1.61 | 1.89 |
| imu_bias | 0.1% | 0.0% | 1.23 | 0.89 |
| imu_gap | 43.0% | 0.0% | 9.83 | 7.43 |
| nominal | 0.0% | 0.0% | 0.27 | 0.74 |
| offset | 100.0% | 0.0% | 6.50 | 5.09 |
| outlier | 99.0% | 0.0% | 7.43 | 0.57 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 4.44% |
| 900 | 4.56% |
| 2250 | 4.40% |
| 4500 | 4.56% |
| 9000 | 4.32% |
