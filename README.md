# Sorting Algorithm Laboratory — Final Round

**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Project stage:** Final Round — four-week continuation of the First-Round laboratory

## Project overview

This is the student's working repository for the Final Round. It is intended to extend the First-Round codebase with Merge Sort and Heap Sort and strengthen the experimental methodology.

First-Round source repository: [DSA-Sorting-Algorithm-Laboratory](https://github.com/Lethanhvinh2007/DSA-Sorting-Algorithm-Laboratory)

The inherited baseline contains Insertion Sort, Selection Sort, Bubble Sort with early exit, and Quick Sort. The Final-Round target is to compare all six algorithms using the same four input classes and input sizes.

## Final-Round requirements

1. Add Merge Sort and Heap Sort and compare all six algorithms on random, nearly sorted, reverse-sorted, and many-duplicates inputs for n = 100, 1,000, 10,000, and 100,000.
2. Select one peer-reviewed paper on comparison sorting or input-adaptive sorting and verify one empirical claim.
3. Implement and measure one realistic workload, such as sorting at least 100,000 CSV/log records by a documented key; report wall-clock time, peak memory, and I/O.
4. Use at least five runs per experiment cell; report median, minimum, and maximum; identify and explain at least one ranking reversal across input types.
5. Compare measured constant factors and operation counts with theoretical analysis, including Knuth as required by the assignment.

## Project documents

- [Week 1 work plan](docs/WEEK1_PLAN.md)
- [Preliminary system design](docs/SYSTEM_DESIGN.md)

## Planned four-week schedule

| Week | Focus | Main outputs |
|---|---|---|
| 1 | Repository analysis and project preparation | Baseline review, gap analysis, research-paper selection, system design |
| 2 | Algorithm implementation | Merge Sort, Heap Sort, six-algorithm correctness tests |
| 3 | Experiments and workload | Repeated benchmark CSV, statistical summaries, real-workload metrics |
| 4 | Analysis and delivery | Complexity analysis, Knuth comparison, final report, AI usage log, defense preparation |

## Development status

This repository is initialized with planning and design documents first. Source code, benchmark results, and research conclusions will be added only after they have been implemented, executed, or verified. No Final-Round benchmark results are claimed at this stage.

## Integrity and reproducibility

Keep raw measurements, environment details, test evidence, and research references. Distinguish planned work from completed work. Do not fabricate benchmark results or claim that a test passed unless it has been run and checked.
