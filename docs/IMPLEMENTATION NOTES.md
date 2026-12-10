# Implementation Notes — Final Round

## First-Round continuation

The First-Round repository supplied the initial project direction and four algorithm families: Insertion Sort, Selection Sort, Bubble Sort with early exit, and Quick Sort. This Final-Round repository establishes a consolidated source layout under `src/`, retains those algorithm families, and adds Merge Sort and Heap Sort.

Reference: [First-Round repository](https://github.com/Lethanhvinh2007/DSA-Sorting-Algorithm-Laboratory).

## Integration changes

- Added a single source tree instead of copying weekly duplicate source folders.
- Added Merge Sort and Heap Sort.
- Extended correctness tests to all six algorithms and cases covering empty, single-element, sorted, reverse-sorted, duplicate, mixed, and negative-value inputs.
- Added a repeated benchmark runner covering four distributions, four sizes, six algorithms, and configurable repetitions (five by default).
- Added sortedness validation for every benchmark trial and CSV export.
- Quick Sort uses median-of-three pivot selection with three-way partitioning. This is a deliberate implementation improvement over the two-way Lomuto partition in the earlier baseline.

## Build and verification status

Build with `make`; run correctness tests with `make test`; run the full benchmark with `make benchmark`.

The source has been committed to the repository, but compilation and execution have not yet been verified in this working session because a local GitHub clone could not be reached. Do not claim that tests passed until `make test` has been run successfully in the target environment.

## Known limitations and next tasks

- Timing currently uses C `clock()` (CPU time), not wall-clock time.
- Peak memory and the realistic CSV/log workload are not implemented yet.
- The benchmark writes raw trial rows; median/minimum/maximum summaries and ranking-reversal analysis remain outstanding.
- A full 5-repetition matrix includes quadratic algorithms on reverse-sorted and random inputs at n=100,000; this may take a substantial amount of time. Start with correctness tests and smaller benchmark sizes while validating the environment.
- Add the selected peer-reviewed research paper and verify its empirical claim.
- Complete the requirement-by-requirement self-explanation and AI usage log.
