# Monte Carlo results: Synthetic data, realistic startup (seed 20261107)

Campaign: `results/final_synthetic.csv`, 9000 runs per filter.

| ID | Requirement | Runs | Passed | Rate | 95% CI | Target | Result |
|---|---|---|---|---|---|---|---|
| R1 | Nominal RMSE <= 0.10 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R2 | Dropout max <= 1.0 m | 1000 | 999 | 99.90% | 99.44 to 99.98% | 95% | PASS |
| R3 | Outlier max <= 0.5 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R4 | Delay max <= 1.0 m | 1000 | 525 | 52.50% | 49.40 to 55.58% | 95% | **FAIL** |
| R5 | IMU bias max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R6 | IMU gap max <= 1.0 m | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 95% | PASS |
| R7 | No divergence, all scenarios | 9000 | 9000 | 100.00% | 99.96 to 100.00% | 100% | PASS |
| R8 | No silent failure: combined | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: delay | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: drift | 1000 | 851 | 85.10% | 82.76 to 87.17% | 99% | **FAIL** |
| R8 | No silent failure: dropout | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_bias | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: imu_gap | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: nominal | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: offset | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R8 | No silent failure: outlier | 1000 | 1000 | 100.00% | 99.62 to 100.00% | 99% | PASS |
| R10 | Nominal: no false alarm | 1000 | 992 | 99.20% | 98.43 to 99.59% | 99% | PASS |

R9: mean nominal position NEES = 0.725, target 0.5 to 1.5: PASS

## Paired comparison with the naive filter (same faults, same noise)

| Scenario | Naive silent failures | Protected silent failures | Naive worst error (m) | Protected worst error (m) |
|---|---|---|---|---|
| combined | 98.6% | 0.0% | 15.49 | 6.28 |
| delay | 45.2% | 0.0% | 1.80 | 2.01 |
| drift | 79.5% | 14.9% | 7.36 | 7.59 |
| dropout | 0.0% | 0.0% | 2.22 | 3.34 |
| imu_bias | 1.3% | 0.0% | 1.27 | 0.82 |
| imu_gap | 0.0% | 0.0% | 0.23 | 0.59 |
| nominal | 0.0% | 0.0% | 0.12 | 0.17 |
| offset | 100.0% | 0.0% | 6.55 | 5.08 |
| outlier | 98.4% | 0.0% | 6.88 | 0.15 |

## Convergence of the silent-failure rate

| Runs used | Rate |
|---|---|
| 450 | 2.22% |
| 900 | 1.89% |
| 2250 | 1.96% |
| 4500 | 1.89% |
| 9000 | 1.66% |
