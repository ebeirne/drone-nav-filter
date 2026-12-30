# Monte Carlo results: Synthetic data (seed 20261110)

Campaign: `results/final_synthetic.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 999 | 99.90% | 99.44 to 99.98% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 519 | 51.90% | 48.80 to 54.98% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 606 | 60.60% | 57.54 to 63.58% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 998 | 99.80% | 99.27 to 99.95% | 99% | PASS |

R9: mean nominal position NEES = 0.709, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.8% | 0.0% | 16.50 | 4.14 |
| delay | 41.6% | 0.0% | 1.76 | 1.80 |
| drift | 80.6% | 39.4% | 7.44 | 7.67 |
| dropout | 0.0% | 0.0% | 1.43 | 1.48 |
| imu_bias | 1.3% | 0.0% | 1.32 | 0.84 |
| imu_gap | 0.0% | 0.0% | 0.22 | 0.61 |
| nominal | 0.0% | 0.0% | 0.12 | 0.13 |
| offset | 100.0% | 0.0% | 6.66 | 5.06 |
| outlier | 98.6% | 0.0% | 7.09 | 0.15 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 4.67% |
| 900 | 4.33% |
| 2250 | 4.00% |
| 4500 | 4.60% |
| 9000 | 4.38% |
