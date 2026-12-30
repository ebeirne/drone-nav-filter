# Monte Carlo results: EuRoC V1_02_medium held out: real IMU and truth, simulated position fixes (seed 20261110)

Campaign: `results/heldout_V1_02_medium.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 955 | 95.50% | 94.03 to 96.62% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 995 | 99.50% | 98.83 to 99.79% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 695 | 69.50% | 66.58 to 72.27% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 645 | 64.50% | 61.48 to 67.41% | 95% | **FAIL** |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 621 | 62.10% | 59.05 to 65.06% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 949 | 94.90% | 93.36 to 96.10% | 99% | **FAIL** |

R9: mean nominal position NEES = 1.301, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.1% | 0.0% | 16.33 | 6.18 |
| delay | 0.5% | 0.0% | 1.13 | 2.66 |
| drift | 80.3% | 37.9% | 7.43 | 7.65 |
| dropout | 0.0% | 0.0% | 2.23 | 2.75 |
| imu_bias | 1.0% | 0.0% | 1.25 | 0.85 |
| imu_gap | 25.6% | 0.0% | 13.20 | 5.44 |
| nominal | 0.0% | 0.0% | 0.40 | 0.68 |
| offset | 100.0% | 0.0% | 6.80 | 5.07 |
| outlier | 99.0% | 0.0% | 7.61 | 0.69 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 4.67% |
| 900 | 4.44% |
| 2250 | 3.91% |
| 4500 | 4.38% |
| 9000 | 4.21% |
