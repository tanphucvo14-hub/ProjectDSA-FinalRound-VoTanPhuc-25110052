# Complexity Analysis

This document describes the algorithm variants currently implemented in `src/sorting_algorithms.c`. The analysis is theoretical; measured runtime and operation-count comparisons must be added only after benchmark execution.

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

_Pending execution of the full benchmark. Do not insert estimated or illustrative values as measured results._
