# Experiment scripts

I used AI to help me automate the Galactus experiments. I wanted to change one setting, repeat the measurement and retain enough of the log to tell whether the engine had used the setting. Some of the most useful results came from the runs that stopped early.

In July I used [galactus-diag.sh](galactus-diag.sh) to run 16 phases of diagnostics. The [July 14 entry](../results/lab-notebook/2026-07-14-1108-v3-diagnostic-run.md) describes the configuration, the measurements and the failures.

[session-10-rerun.sh](session-10-rerun.sh) records the proposed controlled rerun of the first DSpark sweep. The later measurements in [the August common baseline](../results/lab-notebook/2026-08-15-to-16-common-baseline-2tb.md) superseded that protocol. It remains here as part of the experimental record.

The [reproduction guide](../REPRODUCE.md) covers the model file, build, memory population, effective batch sizes, and placement needed to compare another run with these results.

## October 28 Maya sweeps

[maya-prefill-sweep.py](maya-prefill-sweep.py) is the completed chunk/ring harness. [maya-prefill-tp-sweep.py](maya-prefill-tp-sweep.py) is the subsequent TP/workspace harness, intentionally stopped after 15 completed cases; its partial server results and exact scripts as run are in [the collected archive](../results/raw-logs/2026-10-29-maya-collection/README.md). Both are intended for the Linux Maya host, reserve port 8082 for testing, and retain results under `/opt/maya-test-results`. See [the experiment record](../results/lab-notebook/2026-10-28-maya-prefill-and-regression.md) for conditions, limitations, and the quality constraint.

## November 5 Maya v1.1.54 sweep

[maya_benchmark_1154_fixed.py](maya_benchmark_1154_fixed.py) is the supplied historical runner, retained unchanged. It fetches and checks out v1.1.54 in the supplied Maya repository, refreshes the HIP engine, and runs isolated child configurations; it does not make a separate checkout. Production must already be stopped and remains stopped afterward. The [experiment record](../results/lab-notebook/2026-11-05-maya-v1154-prefill-and-peer-ar.md) documents the completed sweep, failed peer retest, dependency and directory-collision failures, and limitations of its blocking reads, cache checks, and quality validation. The file preserves the version used for the sweep.
