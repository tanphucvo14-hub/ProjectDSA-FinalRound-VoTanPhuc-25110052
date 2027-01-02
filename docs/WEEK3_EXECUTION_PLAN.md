# Week 3 Execution Plan

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Course:** Data Structures and Algorithms  
**Status:** Core CI and local Windows workload verification completed; rubric-dependent and final-report actions remain.

## Objective

Move from Week 2 correctness and bounded benchmark verification to evidence-based experimental analysis and a reproducible record-oriented workload. Preserve the existing six sorting implementations.

## Work packages

| ID | Work package | Acceptance evidence | Status |
|---|---|---|---|
| W3-01 | Analyze the Week 2 480-trial CSV artifact | 480 raw rows, 96 summary groups, distribution-based comparisons, limitations documented | Completed; see [WEEK3_BENCHMARK_ANALYSIS.md](WEEK3_BENCHMARK_ANALYSIS.md) |
| W3-02 | Design and run a CSV/log-like workload with at least 100,000 records | Documented schema, deterministic generation, 100,000 rows, sorted output and record-preservation checks | Hosted CI: 3 seeds × 3 algorithms × 3 repetitions (27/27 validated). Initial local Windows run: 9/9 outputs independently validated. Revised local Windows run: 5 repetitions each for Quick/Merge/Heap, 15 measurements and 15/15 output files independently validated on 30 Dec. Dataset is synthetic; confirm whether rubric requires real/openly licensed data |
| W3-03 | Measure realistic workload performance | Wall-clock phases, process peak RSS, logical file-byte counts, environment and commands recorded | CI and local Windows metrics preserved. Process peak RSS is cumulative; isolated per-algorithm peak RSS remains a limitation |
| W3-04 | Validate the selected research claim | Paper claim, method, measured ratios, and limitations documented | Contextual Quick/Heap comparison documented; direct paper-specific empirical comparison and student review remain pending |
| W3-05 | Complete report, AI log, and evidence index | Week 3 report, updated AI Usage Log, evidence directory, passing CI | Report, AI log, self-explanation, and evidence index updated. Student must enter actual working hours and review final submission content |

## Execution rules

1. Commit meaningful changes as they are completed throughout the week.
2. Keep source data, generated data, and derived analysis separate.
3. Reuse the same input records for each algorithm within a seed.
4. Validate sorted order and preservation of every record, not merely key order.
5. Record actual environment details and commands.
6. Never fabricate timings, memory values, I/O counts, test results, or research conclusions.
7. Do not describe the Week 2 n≤1,000 benchmark as the 100,000-record experiment.
8. Clearly label generated synthetic records; do not claim they are externally sourced or openly licensed.

## Verified CI evidence

The latest C build/tests run [51101826479](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479) and full safe benchmark run [51101826643](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826643) both completed successfully on commit [293c472](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/293c4720aae9401524cc377d7ee57887e1a590a0).

The three-seed record-workload artifact is [week3-record-workload, artifact 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108). It contains three 100,000-record input datasets, 27 sorted outputs, 27 raw measurements, per-seed summaries, and environment information. All 27 measurements report `validated=true`.

## Verified local Windows evidence

The student ran GCC 15.2.0 (MSYS2) from Windows PowerShell. The C project compiled successfully using the equivalent direct GCC command because `make` was not available in the PowerShell PATH. The automated suite passed 10/10 test groups across six algorithms.

The initial local 100,000-record workload used seed `20261222`, with three repetitions each for Quick, Merge, and Heap Sort. All nine raw metrics reported `validated=true`; a separate PowerShell check independently verified all nine initial output files. This initial 9-output run is distinct from the revised five-repetition, 15-measurement run documented in `WEEK3_RECORD_WORKLOAD_ANALYSIS.md`. The revised run's 15 output files were independently checked on 30 December: 15/15 passed. Raw metrics, summaries, and both validation evidence sets are committed under [evidence/week-3/windows/](../evidence/week-3/windows/).

No screenshot or exact CPU/Windows build details are claimed because those were not supplied in the terminal output. See [WEEK3_RECORD_WORKLOAD_ANALYSIS.md](WEEK3_RECORD_WORKLOAD_ANALYSIS.md) for separate CI and Windows results and their limitations.

## Remaining actions

1. Check the official rubric wording. If it strictly requires a real or openly licensed CSV/log dataset, add a compliant dataset with source and license documentation.
2. Improve peak-memory methodology by isolating algorithms or using a documented per-run measurement method; do not compare process-lifetime RSS as if it were per-algorithm.
3. Complete the paper-specific empirical comparison only after verifying the paper's actual claim and method.
4. Enter actual personal working hours in [WEEK3_REPORT.md](WEEK3_REPORT.md); do not infer them from CI timestamps.
5. Review the committed evidence and documentation before submitting.
