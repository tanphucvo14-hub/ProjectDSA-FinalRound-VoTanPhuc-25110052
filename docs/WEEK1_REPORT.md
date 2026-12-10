# Week 1 Report — Repository Analysis and Project Preparation

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Reporting period:** Week 1  
**Repository:** [ProjectDSA-FinalRound-VoTanPhuc-25110052](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052)  
**Status:** Initial preparation and documentation completed; local verification and research selection remain in progress.

---

## 1. Overview

The first week focused on establishing the foundation for the Final-Round project. Instead of rewriting the First-Round program, the project will preserve the existing implementation as a baseline and extend it to meet the new requirements.

The main objectives were to organize the working repository, review the inherited sorting laboratory, identify the differences between the First-Round baseline and the Final-Round requirements, and prepare a preliminary system design for the next stages.

## 2. Work completed

### 2.1 Repository initialization and documentation

The Final-Round GitHub repository was confirmed and organized as the main workspace for future development.

The following documentation files are available:

| File | Purpose |
|---|---|
| `README.md` | Introduces the project, scope, requirements, and four-week schedule |
| `docs/WEEK1_PLAN.md` | Defines Week 1 tasks, evidence requirements, risks, and next steps |
| `docs/SYSTEM_DESIGN.md` | Describes the proposed architecture, modules, benchmark process, and workload pipeline |

The First-Round repository is retained as the reference source. The Final-Round repository will contain the extensions, experiments, and final documentation.

### 2.2 First-Round baseline review

The inherited project is a C-based sorting algorithm laboratory. The reviewed baseline describes four sorting algorithms:

1. Insertion Sort
2. Selection Sort
3. Bubble Sort with early termination
4. Quick Sort, using Median-of-Three pivot selection and a Lomuto partition implementation

The existing experiment setup includes four input categories:

- Random data
- Nearly sorted data
- Reverse sorted data
- Data containing many duplicate values

It also defines four input sizes: **100, 1,000, 10,000, and 100,000** elements.

The existing project includes a statistics structure for comparisons, moves, and elapsed time, along with command-line modes for hand-trace tests, edge-case tests, and benchmarking. Benchmark output is written to CSV.

These observations describe the inherited source baseline. They do not, by themselves, prove that the program has been compiled or that its tests have been rerun successfully in the local development environment.

### 2.3 Gap analysis

The main differences between the inherited baseline and the Final-Round target are summarized below.

| Area | First-Round baseline | Final-Round target |
|---|---|---|
| Sorting algorithms | 4 algorithms | 6 algorithms, adding Merge Sort and Heap Sort |
| Input categories | 4 categories | Retain the same 4 categories for fair comparison |
| Input sizes | 4 sizes | Retain 100, 1,000, 10,000, and 100,000 |
| Benchmark repetitions | Existing loop runs one trial per cell | At least 5 trials per experiment cell |
| Statistical reporting | No repeated-trial summary in the inspected loop | Report median, minimum, and maximum |
| Operation metrics | Comparisons and moves | Define and document comparable counters |
| Real-world workload | Not established in the inspected benchmark module | Sort at least 100,000 CSV/log records by a documented key |
| Resource measurement | Not established for the workload | Report wall-clock time, peak memory, and I/O |
| Research verification | Not included in the baseline implementation | Select a peer-reviewed paper and verify one empirical claim |
| Theoretical analysis | Existing algorithm descriptions | Analyze complexity and compare measured operation counts with theory, including Knuth as required |

This analysis indicates that the Final Round requires more than adding two algorithms. It also requires a more rigorous and reproducible experimental process.

### 2.4 Preliminary system design

A preliminary logical architecture was documented. It retains the existing CLI, sorting, data-generation, benchmark, and test modules, while proposing additional components for real-world workload processing and measurement.

The intended workflow is:

1. Generate or load an input dataset.
2. Prepare equivalent input copies for each algorithm.
3. Execute the selected sorting algorithm.
4. Validate sorted order and preservation of input elements.
5. Record operation counters and timing.
6. Repeat each experiment at least five times.
7. Export raw measurements and calculate summary statistics.

The proposed design also separates algorithm-only timing from end-to-end workload timing. This distinction is important because data generation, copying, parsing, and file writing can otherwise distort the comparison.

## 3. Experimental scope and planning calculations

The planned benchmark covers:

- 6 algorithms
- 4 input categories
- 4 input sizes
- At least 5 repetitions per experiment cell

Therefore, the experiment contains:

[
6 \times 4 \times 4 = 96 \text{ experiment cells}
]

At five repetitions per cell, at least:

[
96 \times 5 = 480 \text{ trial records}
]

will be collected.

For each experiment cell, the report will include the median, minimum, and maximum. Raw trial-level data will be preserved in CSV so that the analysis can be checked and reproduced.

## 4. Issues and considerations identified

Several technical issues need attention before the main experiments begin.

### 4.1 Operation-counter definitions

The inherited `moves` metric may combine different operations, such as shifts and swaps. These operations are not necessarily equivalent. The Final-Round implementation must define what counts as a comparison, swap, or move and apply the definitions consistently.

### 4.2 Nearly sorted input generation

The inspected generator creates an ascending array and performs approximately 5% random swaps. This definition should be retained and documented, or changed only with a clear justification before benchmark data is collected.

### 4.3 Timing reliability

Short sorting runs may be affected by timer resolution and measurement overhead. Repeated trials and a clearly documented timing boundary are necessary. The real-world workload must also use wall-clock timing.

### 4.4 Correctness and reproducibility

Every algorithm must be checked for sorted output and preservation of the original elements. The experiment records should include relevant environment information, such as compiler, optimization flags, operating system, CPU, memory, random seed, and input-generation procedure.

### 4.5 Research-paper selection

A peer-reviewed paper and a specific empirical claim still need to be selected and verified. No research claim is treated as confirmed in this report.

## 5. Outstanding work

The following tasks remain to be completed. Their status should be updated only after evidence has been collected.

| Task | Status |
|---|---|
| Final-Round repository and initial documentation | Completed |
| Preliminary review of inherited algorithms and benchmark structure | Completed at source-review level |
| Local compilation of the inherited program | Pending verification |
| Execution and verification of hand-trace tests | Pending verification |
| Audit and execution of edge-case tests | Pending verification |
| Small baseline benchmark and CSV inspection | Pending verification |
| Record compiler and hardware environment | Pending |
| Select a peer-reviewed research paper | Pending |
| Select one empirical claim and define its verification method | Pending |
| Confirm final counter definitions and algorithm interfaces | Pending |

## 6. Plan for Week 2

Week 2 will focus on implementation and correctness:

1. Compile and verify the inherited program locally before modifying it.
2. Review the existing function signatures and statistics interface.
3. Implement Merge Sort and Heap Sort using the project's established coding conventions.
4. Integrate both algorithms into the CLI and test framework.
5. Run correctness tests for all six algorithms, including relevant edge cases.
6. Finalize the definitions of comparisons, swaps, and moves before collecting benchmark data.

The benchmark expansion should begin only after all six algorithms pass the required correctness checks.

## 7. Conclusion

Week 1 established the documentation and preliminary technical direction for the Final-Round Sorting Algorithm Laboratory. The inherited project provides a useful foundation with four sorting algorithms, multiple input categories, benchmark functionality, and CSV output. The gap analysis clarified the additional requirements: two new algorithms, repeated experiments, statistical summaries, research verification, and a realistic data-processing workload.

The next priority is to verify the inherited program in the local environment, then implement and test Merge Sort and Heap Sort. Experimental results and research conclusions will be added only after they have been produced and checked.

---

## References and project links

- [Final-Round working repository](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052)
- [First-Round source repository](https://github.com/Lethanhvinh2007/DSA-Sorting-Algorithm-Laboratory)
- [Week 1 work plan](WEEK1_PLAN.md)
- [Preliminary system design](SYSTEM_DESIGN.md)
