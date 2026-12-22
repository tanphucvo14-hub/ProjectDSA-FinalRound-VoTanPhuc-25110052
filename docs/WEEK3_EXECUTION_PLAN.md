# Week 3 Execution Plan

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Course:** Data Structures and Algorithms  
**Status:** In progress

## Objective

Move from Week 2 correctness and bounded benchmark verification to evidence-based experimental analysis and a realistic record-level workload. Preserve the existing six sorting implementations; do not recreate Merge Sort or Heap Sort.

## Work packages

| ID | Work package | Acceptance evidence | Status |
|---|---|---|---|
| W3-01 | Analyze the Week 2 480-trial CSV artifact | 480 raw rows, 96 summary groups, distribution-based comparisons, limitations documented | Initial analysis completed |
| W3-02 | Design and run a CSV/log-like workload with at least 100,000 records | Documented record schema, deterministic generator, 100,000 rows, sorted output and record-preservation checks | Three-seed CI experiment configured; student local verification pending |
| W3-03 | Measure realistic workload performance | Wall-clock phases, process peak RSS, logical file-byte counts, environment and commands recorded | Three-seed experiment configured; exact algorithm auxiliary heap allocation added; local Windows replication and per-algorithm process memory remain pending |
| W3-04 | Validate the selected research claim | Paper claim, method, measured ratios, and limitations documented | Initial contextual Heap/Quick comparison documented; student review pending |
| W3-05 | Complete report, AI log, and evidence index | Week 3 report, updated AI Usage Log, evidence directory, passing CI | In progress; local validation and final report remain |

## Execution rules

1. Commit meaningful changes as they are completed throughout the week.
2. Keep source data, generated data, and derived analysis separate.
3. Reuse the same input records for each algorithm in a comparison.
4. Validate sorted order and preservation of every record, not merely key order.
5. Record actual environment details and commands.
6. Never fabricate timings, memory values, I/O counts, test results, or research conclusions.
7. Do not describe the Week 2 n≤1,000 benchmark as the 100,000-record experiment.

## Current starting point

The Week 2 artifact has been downloaded and checked. It contains 480 raw trial rows and 96 summary rows for six algorithms, four input distributions, four sizes (100, 250, 500, 1,000), and five repetitions. Initial findings are in [WEEK3_BENCHMARK_ANALYSIS.md](WEEK3_BENCHMARK_ANALYSIS.md).

## Next action

Run the workload on the student's local Windows/MinGW setup, capture terminal and environment evidence, then improve the peak-memory methodology so algorithm-specific memory comparisons are not inferred from one process-lifetime high-water mark.
