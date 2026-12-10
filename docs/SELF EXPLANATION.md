# Self-Explanation — Final-Round Sorting Algorithm Laboratory

> Student note: Review and rewrite this explanation in your own words before submission. You are responsible for understanding and defending every implementation decision. This document intentionally identifies work that is not yet implemented or empirically verified.

## 1. Problem restatement

The project studies how six comparison-based sorting algorithms behave under different input distributions and input sizes. The goal is not merely to produce sorted output: the project must explain correctness, theoretical complexity, operation counts, timing behavior, memory requirements, and differences observed in controlled experiments. It also requires a realistic record-sorting workload and a comparison with published research.

The six algorithms are Insertion Sort, Selection Sort, Bubble Sort with early termination, Quick Sort, Merge Sort, and Heap Sort. The required synthetic inputs are random, nearly sorted, reverse sorted, and duplicate-heavy arrays. Required sizes are 100, 1,000, 10,000, and 100,000.

## 2. Continuation from First Round

The First-Round baseline provided Insertion Sort, Selection Sort, Bubble Sort with early exit, and Quick Sort, along with data generation, test, and benchmark concepts. The Final-Round repository consolidates the source under `src/`, adds Merge Sort and Heap Sort, strengthens test coverage, and adds repeated benchmark output with summary statistics.

The current Quick Sort implementation uses median-of-three pivot selection and three-way partitioning. This differs from the earlier two-way Lomuto implementation and must be described as a deliberate implementation change, not as an unchanged inherited function.

## 3. Self-explanation for each technical requirement

### R1 — Implement six sorting algorithms

- **What:** Implement six functions behind a common `SortStats` interface.
- **Why:** A shared interface makes it possible to run the same test and measurement pipeline against every algorithm.
- **How:** Each function sorts an integer array in ascending order and returns comparison count, element-write count, CPU time, and an error status.
- **Correctness check:** The test runner compares each output with a separately sorted reference array and checks nondecreasing order.
- **Limitations:** The current comparison/move counters are software-defined counts, not direct counts of machine instructions or memory-bus transactions. The Merge Sort allocation-failure path is reported through `error_code`.

### R2 — Compare four distributions and four input sizes

- **What:** Generate random, nearly sorted, reverse-sorted, and many-duplicates arrays at 100, 1,000, 10,000, and 100,000 elements.
- **Why:** Input distribution can change the practical behavior of algorithms, even when asymptotic complexity is unchanged.
- **How:** The benchmark creates one source array per distribution/size cell and copies it before each algorithm trial.
- **Correctness check:** Every trial checks sorted order; the unit tests additionally compare exact output against a reference result.
- **Limitations:** Nearly sorted means an ascending sequence with approximately 5% randomly selected swaps. This is one explicit model, not a universal definition of nearly sorted data.

### R3 — At least five trials and median/minimum/maximum

- **What:** Run at least five trials for each algorithm/distribution/size cell.
- **Why:** One timing sample is too sensitive to scheduling, cache state, and measurement noise.
- **How:** The benchmark writes per-trial records to the raw CSV and computes median, minimum, and maximum CPU time in a separate summary CSV.
- **Correctness check:** Confirm 480 raw data rows for the complete 6 × 4 × 4 × 5 matrix, excluding the header; confirm 96 summary rows, excluding the header.
- **Limitations:** The current algorithm-level timer uses C `clock()`, which measures process CPU time. It is not wall-clock time and must not be presented as such. Repeated trials use the same generated base array within a cell to keep algorithm inputs comparable.

### R4 — Peer-reviewed paper and empirical-claim verification

- **What:** Study Musser's paper on introspective sorting and selection.
- **Why:** It discusses the practical trade-off between Quick Sort's typical speed and its quadratic worst case, and a hybrid fallback strategy.
- **How:** The proposed experiment compares the current median-of-three Quick Sort and Heap Sort under the project's input classes, while explaining that this is a contextual test and not a direct reproduction of Musser's Introsort.
- **Verification:** Record measured data, compiler, hardware, input generation, and run counts before drawing a conclusion.
- **Limitations:** The current code does not implement Introsort. The experiment cannot claim to reproduce the paper's exact implementation or historical machine results.

### R5 — Realistic workload of at least 100,000 CSV/log records

- **What:** Sort a real or openly licensed CSV/log dataset with at least 100,000 records using a documented key.
- **Why:** Integer-array microbenchmarks do not represent parsing, record movement, output writing, or memory use in a data-processing task.
- **Current status:** Not implemented in the current source tree.
- **Required verification:** Document dataset source/license, schema, key, record count, validation, wall-clock duration, peak memory, and I/O volume. Do not substitute synthetic integer-array timing for this requirement.

### R6 — Complexity and Knuth comparison

- **What:** Explain best, average, and worst time complexity and auxiliary space for the exact variants in this repository; compare operation counts with the theoretical analysis and relevant discussion in Knuth.
- **Why:** Complexity analysis explains growth trends, while measured constants explain why algorithms with similar asymptotic bounds may have different observed runtimes.
- **How:** See `COMPLEXITY_ANALYSIS.md`.
- **Limitations:** Theoretical bounds do not predict exact runtime on a particular CPU. Operation-count conventions must be stated before comparing algorithms.

### R7 — Explain a ranking reversal

- **What:** Identify at least one case where the relative performance order of algorithms changes between input types or sizes.
- **Why:** This demonstrates that practical performance depends on data characteristics and implementation constants, not only Big-O notation.
- **How:** Compare median times in the summary CSV for the same size across input classes.
- **Current status:** Pending benchmark data. No ranking reversal is claimed yet.

## 4. Build, test, and reproducibility

The repository provides GCC/Make instructions and a GitHub Actions workflow. The workflow is intended to compile with warnings enabled, run correctness tests, and run a bounded smoke benchmark. A successful CI run must be linked in `TEST_EVIDENCE.md`; local Windows output should also be saved.

## 5. Current limitations that must be disclosed

- The realistic CSV/log workload and resource measurements are not yet implemented.
- The selected paper's proposed empirical check has not yet been run.
- The complete benchmark matrix and its derived ranking analysis have not yet been captured.
- The official `final_project/README.md` grading rubric was not found in this repository at audit time.
- The student must personally review and be able to explain the implementation, AI-assisted changes, and every reported result.
