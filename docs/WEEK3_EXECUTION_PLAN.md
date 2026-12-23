# Week 3 Execution Plan

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Course:** Data Structures and Algorithms  
**Status:** In progress — CI experiment and documentation completed; local and rubric-dependent validation remain.

## Objective

Move from Week 2 correctness and bounded benchmark verification to evidence-based experimental analysis and a reproducible record-oriented workload. Preserve the existing six sorting implementations.

## Work packages

| ID | Work package | Acceptance evidence | Status |
|---|---|---|---|
| W3-01 | Analyze the Week 2 480-trial CSV artifact | 480 raw rows, 96 summary groups, distribution-based comparisons, limitations documented | Completed; see [WEEK3_BENCHMARK_ANALYSIS.md](WEEK3_BENCHMARK_ANALYSIS.md) |
| W3-02 | Design and run a CSV/log-like workload with at least 100,000 records | Documented schema, deterministic generation, 100,000 rows, sorted output and record-preservation checks | Three-seed CI run completed: 3 seeds × 3 algorithms × 3 repetitions; 27/27 output files validated. Dataset is synthetic; confirm whether rubric requires real/openly licensed data |
| W3-03 | Measure realistic workload performance | Wall-clock phases, process peak RSS, logical file-byte counts, environment and commands recorded | CI measurements and environment captured; auxiliary heap allocation reported. Local Windows/MinGW replication and isolated per-algorithm peak RSS remain pending |
| W3-04 | Validate the selected research claim | Paper claim, method, measured ratios, and limitations documented | Contextual Quick/Heap comparison documented; direct paper-specific empirical comparison and student review remain pending |
| W3-05 | Complete report, AI log, and evidence index | Week 3 report, updated AI Usage Log, evidence directory, passing CI | Report, AI log, self-explanation, and evidence index updated; actual student hours and local terminal evidence must still be supplied |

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

The three-seed record-workload artifact is [week3-record-workload, artifact 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108). It contains three 100,000-record input datasets, 27 sorted outputs, 27 raw measurements, per-seed summaries, and environment information. All 27 measurements report `validated=true`. See [WEEK3_RECORD_WORKLOAD_ANALYSIS.md](WEEK3_RECORD_WORKLOAD_ANALYSIS.md) for pooled medians and measurement limitations.

## Remaining actions

1. Run the workload on the student's local Windows/MinGW setup and capture genuine terminal and environment evidence.
2. Check the official rubric wording. If it strictly requires a real or openly licensed CSV/log dataset, add a compliant dataset with source and license documentation.
3. Improve peak-memory methodology by isolating algorithms or using a documented per-run measurement method; do not compare process-lifetime RSS as if it were per-algorithm.
4. Complete the paper-specific empirical comparison only after verifying the paper's actual claim and method.
5. Enter actual personal working hours in [WEEK3_REPORT.md](WEEK3_REPORT.md); do not infer them from CI timestamps.
