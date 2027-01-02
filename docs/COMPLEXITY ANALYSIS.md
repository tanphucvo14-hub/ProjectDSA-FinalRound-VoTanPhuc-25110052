# Complexity Analysis

This document describes the algorithm variants currently implemented in `src/sorting_algorithms.c`. The theoretical bounds are interpreted alongside the preserved Week 2 integer-array benchmark and Week 3 100,000-record CSV workload. These are different experiments and their timing values must not be combined.

| Algorithm / variant | Best time | Average time | Worst time | Auxiliary space | Key reason |
|---|---:|---:|---:|---:|---|
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) | Each key may shift across the sorted prefix |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) | Scans the remaining suffix to find each minimum |
| Bubble Sort, early exit | O(n) | O(n²) | O(n²) | O(1) | Stops after a pass with no swaps; otherwise repeated adjacent passes |
| Quick Sort, median-of-three + three-way partition | O(n log n) on balanced partitions | O(n log n) under typical balanced behavior | O(n²) | O(log n) typical recursion; O(log n) stack bound here due to recursing into smaller partition | Pivot quality affects partition balance; three-way partition handles equal keys efficiently |
| Merge Sort, top-down array merge | O(n log n) | O(n log n) | O(n log n) | O(n) auxiliary array plus O(log n) recursion | Divides into halves and merges all levels |
| Heap Sort, in-place binary max heap | O(n log n) | O(n log n) | O(n log n) | O(1) | Heap construction is O(n); repeated extraction is O(log n) |

## Operation-count conventions

The current `SortStats` uses:
- `comparisons`: key-to-key comparisons performed by the sorting algorithm. Quick Sort includes median-of-three pivot comparisons and partition comparisons. Loop/index checks are not counted.
- `moves`: writes to array elements. An in-place swap is counted as three writes. Insertion Sort counts each shift and final key placement. Merge Sort counts writes into the temporary array and writes back to the input array.
- `time_taken`: CPU time in milliseconds measured with C `clock()`. It is not wall-clock time.

These counts are algorithmic instrumentation, not hardware performance counters. They should be interpreted alongside timing rather than treated as equivalent machine instructions.

## Knuth comparison

The theoretical discussion should be grounded in Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching*, 2nd ed., Addison-Wesley, 1998. Use Knuth's treatment of comparison counts and sorting methods to frame the expected growth and distinguish comparisons from data movements.

The final report should:
1. State which operation count is being compared (key comparisons, exchanges, or data movements).
2. Avoid claiming that this project's `moves` counter is identical to Knuth's count unless the definitions match.
3. Compare observed growth across n values with the theoretical order of growth.
4. Explain deviations through input distribution, pivot behavior, memory traffic, compiler optimization, cache effects, and measurement noise.
5. Include measured values only from the preserved raw/summary CSV files.

## Measured analysis

### Week 2 integer-array benchmark

The preserved Week 2 artifact contains 480 raw trial rows and 96 summary groups: six algorithms, four input distributions, four sizes (100, 250, 500, and 1,000), and five repetitions per cell. The benchmark reports CPU time measured with C `clock()`, not wall-clock time.

At n = 1,000, the recorded medians show a Quick Sort / Merge Sort ranking reversal:
- Random: Quick 0.028 ms; Merge 0.034 ms.
- Nearly sorted: Quick 0.023 ms; Merge 0.018 ms.
- Reverse sorted: Quick 0.031 ms; Merge 0.016 ms.
- Many duplicates: Quick 0.008 ms; Merge 0.021 ms.

These results show that the observed ranking depends on input distribution in this benchmark environment. They do not establish a universal performance ordering. The operation-count discussion and full selected n=1,000 table are in `docs/WEEK3_BENCHMARK_ANALYSIS.md`.

### Week 3 local Windows CSV workload

The revised 15-column raw CSV contains five measurements per algorithm for 100,000 synthetic records, seed `20261222`. Median results from the committed summary are:

| Algorithm | Median comparisons | Median moves | Median sort time (ms) | Median total wall time (ms) |
|---|---:|---:|---:|---:|
| Quick Sort | 2,920,858 | 4,413,873 | 8.4832 | 147.8251 |
| Merge Sort | 1,536,231 | 3,337,856 | 8.9573 | 148.9185 |
| Heap Sort | 3,019,651 | 4,725,297 | 9.6838 | 151.6151 |

For this workload and implementation, Merge Sort recorded fewer comparisons and moves than Quick Sort and Heap Sort, while Quick Sort recorded the lowest median sort-phase and total wall time. The total workload time includes reading and writing CSV records, so it is not an isolated sorting-kernel comparison. These results are specific to the recorded Windows environment, generated data, compiler build, and measurement procedure.

Independent validation covered all 15 generated output files: each contained 100,000 rows, with zero duplicate, missing, or unknown IDs and zero content mismatches; timestamp order and ID tie-break order passed. See `evidence/week-3/windows/output-validation-15runs.csv` and `validation-report-15runs.txt`.

### Knuth comparison — scope and limitation

Knuth's *The Art of Computer Programming, Volume 3: Sorting and Searching* provides the theoretical context for comparison counts and data movements. The project's `comparisons` and `moves` counters are project-defined instrumentation. In particular, a swap is counted as three element writes, and Merge Sort counts writes to its temporary array and back to the input array. Do not claim these are numerically identical to Knuth's accounting unless the definitions are aligned.

The current measurements can be compared qualitatively with asymptotic growth and with each other under the stated counter definitions. A rigorous, page-specific Knuth comparison still requires the student to consult the cited edition and identify the exact passage/definition used. No unsupported numerical claim about Knuth is made here.

### Interpretation limits

- Week 2 CPU-time measurements and Week 3 wall-clock workload measurements are not directly interchangeable.
- The Week 3 records are synthetic, not externally sourced real-world/openly licensed data.
- `process_peak_rss_kb` is a process-lifetime high-water mark across sequential runs, not per-algorithm peak RSS.
- Input/output byte counts are logical file sizes, not physical disk-I/O counters.
- Operation counts are instrumentation, not hardware instruction or memory-bus counters.

