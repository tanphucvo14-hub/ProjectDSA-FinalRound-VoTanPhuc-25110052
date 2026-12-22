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
| W3-02 | Design a CSV/log-like workload with at least 100,000 records | Documented record schema, sort key, deterministic generator, data-integrity checks | Pending |
| W3-03 | Measure realistic workload performance | Wall-clock time, peak memory, I/O metrics, environment and commands recorded | Pending |
| W3-04 | Validate the selected research claim | Paper claim, method, measured ratios, and limitations documented | Pending |
| W3-05 | Complete report, AI log, and evidence index | Week 3 report, updated AI Usage Log, evidence directory, passing CI | In progress |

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

Inspect the existing C data-generation and benchmark interfaces, then design a separate record-level workload so the original integer sorting benchmark remains intact and the new experiment can measure realistic record sorting, memory, and I/O independently.
