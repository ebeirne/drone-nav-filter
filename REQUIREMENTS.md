# Requirements (frozen before the first Monte Carlo campaign)

Changing a limit after seeing results must be recorded in TEST_LOG.md with the reason.
"Error" = 3D distance between estimated and true position.

| ID | Scenario | Requirement | Pass rate |
|----|----------|-------------|-----------|
| R1 | No faults | RMSE <= 0.10 m | >= 99% of runs |
| R2 | Aiding dropout, 0.5 to 5 s | Max error <= 1.0 m | >= 95% of runs |
| R3 | Outliers, 1 to 20 m | Max error <= 0.5 m | >= 99% of runs |
| R4 | Aiding delay, 0.05 to 0.5 s | Max error <= 1.0 m | >= 95% of runs |
| R5 | IMU bias step | Max error <= 1.0 m | >= 95% of runs |
| R6 | IMU data gap, 0.05 to 1 s | Max error <= 1.0 m | >= 95% of runs |
| R7 | Every scenario | No NaN or divergence past 10 m | 100% of runs |
| R8 | Every scenario | Never error > 1.0 m for > 0.5 s while reporting HEALTHY | >= 99% of runs |
| R9 | No faults | Mean position NEES between 0.5 and 1.5 | Campaign mean |
| R10 | No faults | Never leaves HEALTHY (no false alarm) | >= 99% of runs |

R8 is the most important requirement. A navigation system that is wrong and knows it
can be handled. One that is wrong and reports healthy cannot.

R10 was added after the first development campaign, before any final campaign. Without it,
R8 can be passed by a filter that flags itself almost all the time. See TEST_LOG.md.
