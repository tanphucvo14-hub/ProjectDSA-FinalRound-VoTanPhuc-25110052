# Week 1 — Repository Technical Snapshot

> This file is a supplementary technical snapshot stored in GitHub. The official Week 1 report is the Markdown content submitted through the course website; this file does not replace that submission.

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Repository:** [ProjectDSA-FinalRound-VoTanPhuc-25110052](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052)

## 1. Work available in the repository

The current source tree contains six sorting algorithms:

1. Insertion Sort
2. Selection Sort
3. Bubble Sort with early exit
4. Quick Sort using median-of-three pivot selection and three-way partitioning
5. Merge Sort
6. Heap Sort

The C project is organized into sorting, data generation, test-case, benchmark, and command-line modules under `src/`. Supporting design, complexity, requirement-traceability, self-explanation, research, and AI-use documents are stored under `docs/` and `research/`.

## 2. Automated correctness checks

The test runner applies all six algorithms to representative cases: empty input, one element, sorted input, reverse-sorted input, duplicate values, mixed values, negative and positive values, deterministic pseudo-random values, and invalid negative-length input. Each valid case is checked against a reference sorted result and for sorted order.

The latest recorded GitHub Actions verification is [Run #33 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48724763242), associated with commit [1987a13](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/1987a13513afbbe5d5a4b187f9a4b4e31694f972). The workflow completed:
- Build with warnings enabled.
- Automated correctness-test command.
- Bounded benchmark smoke test.

This CI result is evidence of the automated checks on GitHub's Ubuntu runner. It is not evidence of a complete 480-trial experiment or a local Windows run.

## 3. Complexity and experimental preparation

The repository contains theoretical time/space complexity analysis and a discussion of operation-count conventions and Knuth's sorting analysis. The benchmark module supports four input distributions, six algorithms, four input sizes, repeated trials, and raw/summary CSV output.

The planned complete experiment comprises 96 algorithm/input/size combinations and five repetitions per combination, for 480 trial records. The complete benchmark results must be generated and preserved before reporting measured comparisons.

## 4. Verified commit history cited for Week 1

The seven commit references below were individually resolved in this repository:

1. [3ccb40f](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/3ccb40fc5d612208fae59b45d0556c279d7c959c) — sorting algorithm implementation.
2. [23d48c4](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/23d48c45cb378b8163ec99d868f713e4d59e362d) — complexity analysis.
3. [902ad10](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/902ad10def8ef9301b0a314e7ae020269915d31e) — automated test cases.
4. [5422d58](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/5422d58173775ec4b075602eda903cb22122be34) — deterministic random and invalid-input tests.
5. [04a1dd1](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/04a1dd1e9df7453030c58a6034926de7ccfce093) — preliminary system design.
6. [a070ac7](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/a070ac7c38058faa7443781fa917001215564592) — self-explanation document.
7. [6011fb5](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/6011fb5c309dc83a53e3e0838ab2dc6767de6f09) — AI usage log.

## 5. Remaining work and evidence boundaries

The following items are not claimed as complete:

- Local Windows build and test output.
- Full benchmark execution and preservation of all 480 raw trial records.
- Real-world CSV/log workload of at least 100,000 records.
- Wall-clock, peak-memory, and I/O measurements for that workload.
- Empirical verification of the selected research claim.
- Final measured ranking and ranking-reversal analysis.

The evidence index and test instructions are available in [evidence/week-1/README.md](../evidence/week-1/README.md) and [docs/TEST_EVIDENCE.md](TEST_EVIDENCE.md). Add screenshots, terminal logs, and generated CSV files only after actually producing them. Do not replace pending items with estimates or fabricated evidence.
