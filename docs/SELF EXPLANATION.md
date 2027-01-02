# Self-Explanation — Final-Round Sorting Algorithm Laboratory

> Student note: Review and rewrite this explanation in your own words before submission. You are responsible for understanding and defending every implementation decision. Status statements below distinguish implemented work from requirements that may still need rubric confirmation or local verification.

## 1. Problem restatement

The project studies how six comparison-based sorting algorithms behave under different input distributions and input sizes. The goal is not merely to produce sorted output: the project must explain correctness, theoretical complexity, operation counts, timing behavior, memory requirements, and differences observed in controlled experiments. It also includes a record-oriented CSV workload and a comparison with published research.

The six algorithms are Insertion Sort, Selection Sort, Bubble Sort with early termination, Quick Sort, Merge Sort, and Heap Sort. The benchmark covers random, nearly sorted, reverse sorted, and duplicate-heavy arrays. The complete benchmark matrix uses sizes 100, 1,000, 10,000, and 100,000 where the safe execution plan permits; the bounded full six-algorithm benchmark is separately documented.

## 2. Continuation from First Round

The First-Round baseline provided Insertion Sort, Selection Sort, Bubble Sort with early exit, and Quick Sort, along with data generation, test, and benchmark concepts. The Final-Round repository consolidates the source under `src/`, adds Merge Sort and Heap Sort, strengthens test coverage, and adds repeated benchmark output with summary statistics.

The current Quick Sort implementation uses median-of-three pivot selection and three-way partitioning. This differs from the earlier two-way Lomuto implementation and must be described as a deliberate implementation change, not as an unchanged inherited function.

## 3. Self-explanation for each technical requirement

### R1 — Implement six sorting algorithms

- **What:** Implement six functions behind a common `SortStats` interface.
- **Why:** A shared interface makes it possible to run the same test and measurement pipeline against every algorithm.
- **How:** Each function sorts an integer array in ascending order and returns comparison count, element-write count, CPU time, and an error status.
- **Correctness check:** The test runner compares each output with a separately sorted reference array and checks nondecreasing order.
- **Limitations:** The current comparison/move counters are software-defined counts, not direct counts of machine instructions or memory-bus transactions. Merge Sort allocation failure is reported through its error status.

### R2 — Compare input distributions and sizes

- **What:** Generate random, nearly sorted, reverse-sorted, and many-duplicates arrays.
- **Why:** Input distribution can change practical algorithm behavior, even when asymptotic complexity is unchanged.
- **How:** The benchmark creates one source array per distribution/size cell and copies it before each algorithm trial.
- **Correctness check:** Every trial checks sorted order; unit tests additionally compare exact output against a reference result.
- **Limitations:** Nearly sorted means an ascending sequence with approximately 5% randomly selected swaps. This is one explicit model, not a universal definition of nearly sorted data.

### R3 — Repeated trials and summary statistics

- **What:** Run repeated trials for each algorithm/distribution/size cell and report median, minimum, and maximum.
- **Why:** One timing sample is too sensitive to scheduling, cache state, and measurement noise.
- **How:** The benchmark writes per-trial records to raw CSV and computes summary statistics separately.
- **Correctness check:** The preserved Week 2 artifact contains 480 raw data rows (excluding the header) and 96 summary rows.
- **Limitations:** The algorithm-level benchmark timer uses C `clock()`, which measures process CPU time. It is not wall-clock time. Repeated trials use the same generated base array within a cell to keep algorithm inputs comparable.

### R4 — Peer-reviewed paper and empirical-claim verification

- **What:** Study David R. Musser's paper on introspective sorting and selection.
- **Why:** It discusses the practical trade-off between Quick Sort's typical speed and its quadratic worst case, and a hybrid fallback strategy.
- **How:** The project compares its current Quick Sort and Heap Sort results as contextual evidence while explaining the conceptual relevance of worst-case protection.
- **Verification:** Record measured data, compiler, hardware, input generation, and run counts before drawing a conclusion.
- **Limitations:** The current code does not implement Introsort. The experiment is not a direct reproduction of Musser's implementation or historical machine results. The paper-specific empirical comparison still needs to be completed and carefully framed.

### R5 — CSV/log record workload

- **What:** Process at least 100,000 CSV/log-like records with a documented sort key.
- **Why:** Integer-array microbenchmarks do not represent parsing, record serialization, validation, or resource use in a data-processing task.
- **How:** `src/record_workload.c` generates deterministic shuffled CSV datasets with 100,000 records per seed. Each record has an ID, timestamp, severity, and message. The program uses indirect sorting: Quick, Merge, or Heap Sort reorders integer record IDs by the logical key `(timestamp_ms ASC, id ASC)`, then the program writes the corresponding complete records.
- **Correctness check:** The latest 15-column CI artifact (run #126) contains three seeds × three algorithms × three repetitions = 27 output files and 27 raw measurement rows. All measurements report `validated=true`; independent inspection confirmed 100,000 rows, unique IDs, expected order, and full record preservation in every output. The revised local Windows run is preserved in `evidence/week-3/windows/`; five repetitions per algorithm are present, and the independent 15-output validation report records 15/15 PASS.
- **Measurements:** The revised 15-column raw CSV records read, sort, write, and total wall-clock durations; process high-water RSS; logical input/output CSV byte counts; and the `comparisons` and `moves` counters returned by `SortStats`. The previous raw schema omitted those two counters.
- **Important dataset limitation:** The current records are synthetic and generated by the program. They are not a real-world downloaded dataset or an external openly licensed dataset. If the official rubric explicitly requires real/openly licensed data, R5 is only partially satisfied until such a dataset and its provenance/license are added. Do not describe the synthetic dataset as real-world data.
- **Resource limitations:** Process peak RSS is cumulative across sequential algorithm runs, not per-algorithm peak memory. Auxiliary heap bytes exclude stack, shared workload arrays, allocator metadata, and runtime overhead. File-byte totals are logical I/O volume, not physical disk counters.

### R6 — Complexity and Knuth comparison

- **What:** Explain best, average, and worst time complexity and auxiliary space for the exact variants in this repository; compare operation counts with theoretical analysis and relevant discussion in Knuth.
- **Why:** Complexity analysis explains growth trends, while measured constants explain why algorithms with similar asymptotic bounds may have different observed runtimes.
- **How:** See `COMPLEXITY_ANALYSIS.md`.
- **Limitations:** Theoretical bounds do not predict exact runtime on a particular CPU. Operation-count conventions must be stated before comparing algorithms.

### R7 — Explain a ranking reversal

- **What:** Identify at least one case where the relative performance order of algorithms changes between input types or sizes.
- **Why:** This demonstrates that practical performance depends on data characteristics and implementation constants, not only Big-O notation.
- **How:** The Week 2 benchmark analysis compares median times for the same size across input classes. At n=1,000, Quick Sort was faster than Merge Sort on random and duplicate-heavy inputs, while Merge Sort was faster on nearly-sorted and reverse-sorted inputs.
- **Limitations:** This is an observed result from the recorded benchmark environment and input generator, not a universal rule.

## 4. Build, test, and reproducibility

The repository provides GCC/Make instructions and GitHub Actions workflows. The latest Week 3 workflow completed the C build/tests and uploaded the three-seed record workload artifact. The artifact and its analysis are linked from `evidence/week-3/README.md`.

Local Windows/MinGW reproduction was performed by the student on 2026-12-24. The revised raw/summary CSVs and independent 15/15 output-validation evidence are committed under `evidence/week-3/windows/`. The student should still perform a clean-checkout build/test before final submission.

## 5. Current limitations that must be disclosed

- Confirm whether the official rubric requires a real/openly licensed dataset; the current 100,000-record dataset is synthetic.
- The selected paper's empirical comparison is contextual and is not a direct Introsort implementation or reproduction.
- Process high-water RSS is not isolated per-algorithm peak memory.
- Logical CSV byte counts are not physical disk-I/O counters.
- A clean-checkout build/test and final verification of the committed evidence remain necessary before submission.
- The student must personally review and be able to explain the implementation, AI-assisted changes, and every reported result.
