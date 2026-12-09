# Week 1: Work Plan — Repository Analysis and Project Preparation

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc — **Student ID:** 25110052  
**Duration:** Week 1 of the four-week project  
**Status:** Planned work. Update completion only after producing evidence.

## 1. Purpose

Week 1 establishes a reliable starting point for the Final Round. The project continues the First-Round implementation rather than being rewritten from scratch. The goals are to understand the inherited code, verify its behavior locally, identify gaps against the Final-Round requirements, and prepare an extension plan for six algorithms.

This is a work plan, not a claim that the tasks have already been completed.

## 2. First-Round baseline

Reference repository: [DSA-Sorting-Algorithm-Laboratory](https://github.com/Lethanhvinh2007/DSA-Sorting-Algorithm-Laboratory)

The inspected README and source files describe:
- Four algorithms: Insertion Sort, Selection Sort, Bubble Sort with early exit, and Quick Sort.
- Quick Sort uses Median-of-Three pivot selection and a Lomuto partition implementation.
- Four input classes: random, nearly sorted, reverse sorted, and many duplicates.
- Four input sizes: 100, 1,000, 10,000, and 100,000.
- A SortStats structure with comparisons, moves, and time_taken.
- CLI modes for hand-trace tests, edge-case tests, benchmark execution, and combined execution.
- Benchmark output written to CSV.

These are inherited features to inspect and verify locally. Reading the source is not the same as independently rerunning its tests.

## 3. Week 1 tasks

### Task 1 — Repository setup and preservation
1. Confirm access to the student's Final-Round repository.
2. Keep the First-Round repository as the reference source.
3. Use the student's repository as the working repository for Final-Round changes.
4. Record the source repository URL and baseline revision/commit.
5. Do not overwrite or delete the inherited source.

**Evidence:** repository links, baseline revision, and a screenshot or terminal log showing the local project can be opened.

### Task 2 — Codebase and architecture review

| Module | Responsibility to inspect |
|---|---|
| main.c | CLI menu and command-line dispatch |
| sorting_algorithms.c/.h | Sorting implementations and statistics |
| data_generator.c/.h | Input generation, copying, printing, sortedness check |
| benchmark.c/.h | Benchmark loops and CSV output |
| test_cases.c/.h | Hand-trace and edge-case tests |

For each module, record public functions, inputs, outputs, dependencies, and limitations found during inspection.

### Task 3 — Build and baseline verification
1. Follow the inherited build instructions.
2. Compile the original program without changing algorithm implementations.
3. Run the hand-trace example and independently verify its sorted output.
4. Run the edge-case command and inspect exactly which algorithms each case exercises.
5. Run a small benchmark first; do not start the full benchmark until runtime and output are understood.
6. Save terminal output or screenshots as evidence.

A test is verified only after it has actually been run and its output checked. Record failures and environment details.

### Task 4 — Final-Round gap analysis

| Requirement | First-Round baseline | Final-Round work |
|---|---|---|
| Algorithms | Four | Add Merge Sort and Heap Sort |
| Input classes | Four classes | Use the same four for all six algorithms |
| Input sizes | 100, 1,000, 10,000, 100,000 | Use the same sizes in the six-algorithm comparison |
| Repetitions | Inspected benchmark loop runs once per cell | At least five trials per cell; report median, min, max |
| Counters | comparisons and moves | Define consistent, documented comparison/movement metrics |
| Timing | clock()-based time_taken in current interface | Add suitable wall-clock measurement for real workload |
| Real workload | Not established in inspected benchmark module | Sort at least 100,000 CSV/log records by a documented key; report wall-clock time, peak memory, I/O |
| Research | Not part of inspected benchmark implementation | Select one peer-reviewed paper and test one empirical claim |
| Statistics | No repeated-trial summary in inspected benchmark loop | Analyze repeated runs and explain a ranking reversal across input types |
| Theory | Existing algorithm descriptions | Analyze time/space complexity and compare operation counts with Knuth |

### Task 5 — Research paper selection
1. Find a peer-reviewed paper on comparison sorting or input-adaptive sorting.
2. Verify its venue and bibliographic details.
3. Select one specific empirical claim that can be tested.
4. Record the paper's experimental conditions and differences from this project.
5. Do not claim agreement or disagreement until the experiment is run.

**Output:** citation, DOI/link, short summary, selected claim, and proposed verification method.

### Task 6 — Extension and experiment plan

Prepare the approach for Merge Sort and Heap Sort:
- Function signatures consistent with the inherited sorting interface.
- Shared correctness checks.
- Explicit comparison and movement/swap counting.
- Temporary-memory considerations for Merge Sort.
- In-place heap representation and auxiliary-space considerations for Heap Sort.
- A common benchmark interface so all algorithms receive equivalent input copies.

## 4. Week 1 deliverables

1. Repository and module map.
2. Build/run record for the inherited program.
3. Baseline test evidence.
4. Gap-analysis table against Final-Round requirements.
5. One selected peer-reviewed paper and one testable claim.
6. Preliminary six-algorithm integration design.
7. This report updated with actual status, evidence links, issues, and next actions.

## 5. Completion log

Update only after the work has actually been performed.

| Item | Status | Evidence / notes |
|---|---|---|
| Repository setup and baseline revision recorded | Not started | |
| Source modules reviewed | Not started | |
| Original program compiled | Not started | |
| Hand-trace case verified | Not started | |
| Edge cases audited and run | Not started | |
| Baseline benchmark inspected | Not started | |
| Gap analysis completed | Initial source review only | Update after local verification |
| Peer-reviewed paper selected | Not started | |
| Six-algorithm extension plan reviewed | Not started | |

## 6. Risks and decisions

- **Counter semantics:** the inherited moves field combines shifts and swaps. These are not automatically equivalent. Define metrics precisely and do not compare unlike operations as if identical.
- **Nearly-sorted generation:** the inspected generator starts with an ascending array and performs approximately 5% random swaps. Keep and document this definition, or justify a change before collecting results.
- **Timing resolution:** short runs may be affected by timer resolution and overhead. Use repeated trials and document timing boundaries.
- **Test coverage:** verify whether each edge case is run against every algorithm; do not infer coverage from comments or headings.
- **Reproducibility:** record compiler, optimization flags, OS, CPU, memory, random-seed policy, data-generation procedure, and run count.

## 7. Week 2 preview

After Week 1 review, Week 2 focuses on implementing and integrating Merge Sort and Heap Sort, adding shared correctness tests, and preparing the six-algorithm benchmark pipeline. Begin implementation only after reviewing existing interfaces and counter definitions.
