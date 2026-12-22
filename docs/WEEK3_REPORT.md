# Week 3 Progress Report

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Reporting period:** Week 3  
**Actual working time:** [Enter the actual hours you personally spent. Do not estimate or copy the CI runtime.]

## 1. Work completed

Week 3 focused on analyzing the Week 2 benchmark data and extending the project with a realistic CSV/log record workload.

### 1.1 Week 2 benchmark analysis

- Retrieved and inspected the preserved 480-trial GitHub Actions artifact.
- Verified 480 raw trial rows, 96 summary groups, six algorithms, four input distributions, four safe input sizes (100, 250, 500, 1,000), and five repetitions per experiment cell.
- Confirmed that all recorded trials reported sorted output.
- Compared median CPU time, comparisons, and moves across input distributions.
- Identified an observed Quick Sort versus Merge Sort ranking reversal at n=1,000: Quick Sort was faster on random and duplicate-heavy inputs, while Merge Sort was faster on nearly-sorted and reverse-sorted inputs.
- Documented the limitations of the single seed and CPU-time measurements.

Detailed analysis: [WEEK3_BENCHMARK_ANALYSIS.md](WEEK3_BENCHMARK_ANALYSIS.md).

### 1.2 100,000-record CSV workload

- Added `src/record_workload.c` and `src/record_workload.h`.
- Added the `--record-workload` command to `src/main.c).
- Added a reproducible `make record-workload` target.
- Generated a shuffled CSV dataset containing 100,000 log-like records with ID, timestamp, severity, and message fields.
- Implemented indirect record sorting using Quick Sort, Merge Sort, and Heap Sort. The sort key is `(timestamp_ms ASC, id ASC)); the existing algorithms reorder record IDs, and the program writes the complete records in sorted order.
- Added record-preservation and sorted-order validation.
- Measured read, sort, write, and total wall-clock phases; process peak RSS; and logical input/output file bytes.
- Integrated the workload and environment capture into GitHub Actions.

The 100,000-record workload intentionally runs Quick, Merge, and Heap Sort. The quadratic Insertion, Selection, and Bubble Sort algorithms remain covered by the bounded six-algorithm benchmark and are not run at this scale.

### 1.3 Verified results

GitHub Actions [run 51095445720](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095445720) passed the build, correctness tests, bounded benchmark, environment capture, and 100,000-record workload.

| Algorithm | Median sort time (ms) | Median total time (ms) |
|---|---:|---:|
| Quick Sort | 9.771 | 60.965 |
| Merge Sort | 9.588 | 62.805 |
| Heap Sort | 11.371 | 62.432 |

Each algorithm was run three times on the same generated input (seed `20261222`). The input and each output CSV contained 100,000 records and 2,577,823 bytes. Independent inspection confirmed that all nine output files preserved all record fields and contained the expected sorted order.

The maximum process high-water RSS recorded was 10,140 KB (about 9.9 MiB). This is a process-lifetime peak across sequential algorithm runs, not a separate peak-memory measurement for each algorithm. I/O values are logical CSV file bytes, not physical disk-I/O counters.

Runner environment: Ubuntu-based GitHub-hosted runner, Intel Xeon Platinum 8573C, 4 vCPUs, 15 GiB RAM, GCC 15.2.0, flags `-std=c11 -O2 -Wall -Wextra -Wpedantic`.

Detailed results and artifact provenance: [WEEK3_RECORD_WORKLOAD_ANALYSIS.md](WEEK3_RECORD_WORKLOAD_ANALYSIS.md) and [evidence/week-3/README.md](../evidence/week-3/README.md).

## 2. Commit evidence

- [81cd67e](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/81cd67e13947ce0341fea20e52595db107b63977) — add evidence-based Week 2 benchmark analysis.
- [1c0287c](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/1c0287caa909216b788246b5e3d2268abe353521) — implement reproducible CSV record workload and resource metrics.
- [4547b2d](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/4547b2d277372abd31caa8f626482ddf0dd7349d) — run and preserve the 100,000-record workload in CI.
- [0392178](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/039217893c2b268d2ff6b576927d517c569305a9) — capture compiler and runner environment.
- [683d774](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-VoTanPhuc-25110052/commit/683d774f17e89c18dcff0f78420c39a64bf372ce) — finalize workload analysis and record-preservation evidence.

## 3. Self-review and remaining limitations

The main Week 3 improvement is the transition from a small integer-array benchmark to a reproducible record-level CSV workload. The new experiment demonstrates that the project can parse, sort, validate, and serialize 100,000 records while retaining the original six-algorithm implementation.

The current results are preliminary and have important limitations:

1. The workload was verified on GitHub-hosted Ubuntu; local Windows/MinGW execution is still pending.
2. The record sort is indirect: the algorithms sort record IDs, not the complete record structs in-place.
3. Process peak RSS is a cumulative process high-water mark and cannot be used to rank per-algorithm memory use.
4. I/O metrics count logical CSV file bytes, not physical disk operations.
5. Three repetitions and one seed are insufficient for broad performance claims.

The AI Usage Log was updated to disclose assistance with benchmark analysis, workload implementation, CI integration, and technical writing. The student must review the implementation and be able to explain and defend these design choices.

## 4. Plan for Week 4

1. Reproduce the 100,000-record workload locally on Windows/MinGW and save terminal evidence.
2. Improve the memory experiment by isolating algorithms or using a documented per-run peak-memory method.
3. Add independent dataset seeds while keeping input data matched across algorithms.
4. Add physical I/O measurements only if required by the official rubric and if a reliable platform-specific method is available.
5. Complete the selected research-paper comparison and the final ranking-reversal analysis.
6. Update the final empirical analysis, requirement traceability, test evidence, and oral-defense notes.
7. Continue making meaningful commits throughout the week rather than concentrating them near submission.

## 5. AI usage disclosure

ChatGPT assisted with the analysis of the Week 2 CSV artifact, the design and implementation of the Week 3 record workload, CI integration, and documentation. The student is responsible for reviewing the source code, reproducing the experiments, verifying all results, and ensuring that the submitted explanations reflect their own understanding.
