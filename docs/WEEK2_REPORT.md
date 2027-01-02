# Week 2 Progress Report

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Reporting period:** Week 2

**Actual working time:** [Enter the actual hours spent; the 12-hour allocation below is an estimate, not a verified timesheet.]

## 1. Time allocation (planning reference)

| Activity | Time |
|---|---:|
| Review Merge Sort | 1 hour |
| Review Heap Sort | 1 hour |
| Verify six-algorithm integration | 1.5 hours |
| Test four generated input distributions | 2 hours |
| Verify correctness and invalid-input handling | 1.5 hours |
| Review comparison and movement counters | 1.5 hours |
| Run bounded benchmark and inspect CSV output | 2 hours |
| Update documentation and evidence | 1.5 hours |
| **Total planning estimate** | **12 hours** |

## 2. Work completed

Week 2 focused on reviewing the six-algorithm implementation, strengthening correctness verification, and improving the reliability of benchmark results.

1. **Merge Sort and Heap Sort review:** Reviewed the Merge Sort merge procedure, temporary-buffer allocation handling, Max Heap construction, and sift-down operation. Both algorithms are already present in `src/sorting_algorithms.c`; this week's work is a review and verification activity, not a claim that these files were newly created this week.
2. **Six-algorithm integration:** Confirmed that Insertion Sort, Selection Sort, Bubble Sort, Quick Sort, Merge Sort, and Heap Sort are registered through the common algorithm interface used by the test runner and benchmark.
3. **Four-distribution correctness testing:** Extended the automated test runner so all six algorithms are checked against random, nearly-sorted, reverse-sorted, and duplicate-heavy generated inputs.
4. **Invalid-input handling:** Added checks for negative array lengths, NULL pointers with positive lengths, and NULL pointers with zero length for every algorithm.
5. **Benchmark correctness validation:** Improved the benchmark so each algorithm's output is checked for sorted order and compared element-by-element with an independently sorted reference array. This helps detect lost or duplicated values that a sortedness-only check could miss.
6. **Documentation and evidence:** Added a Week 2 evidence index and updated the test-evidence documentation with the new test scope and commit references.

### Commit evidence

- [b8cf93a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/b8cf93a9571c23b537d98f4a308fe627572dfc1b) — extend correctness tests to four generated distributions and invalid arguments.
- [52e1660](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/52e1660a5c5e17d161d7f3ffb7e864eb249440d5) — validate benchmark output against a sorted reference and verify element preservation.
- [f865dd3](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/f865dd3125289461cb8a3e6822188321ca94bb85) — improve benchmark failure diagnostics.
- [222c029](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/222c029d7e47cb93982c37a165145dd9706ce136) — document Week 2 test improvements.
- [fcb31b4](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/fcb31b4d0d677df427cabb5e8b2331375772e57a) — add the Week 2 evidence index.
- [679aa2a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/679aa2a23254bcb9d6fee406265f36868b1335b7) — link Week 2 evidence from the project README.
- [90fc9a0](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/90fc9a06a4ddfc2cc9aca569e6c7d01b85309e3a) — retain smoke benchmark CSVs as GitHub Actions artifacts.
- [7c9aef4](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/7c9aef4526e4dca440d9ff30ccd69ce9dcb3ce27) — set the safe benchmark size matrix.
- [9eca4a6](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/9eca4a6c5e696d9b70a67c648dc1395db27403c4) — add the reproducible safe benchmark Make target.
- [f4754ae](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/f4754ae6d206b0d4bac8743f42a91fcd655e22e7) — add the full safe benchmark workflow.

## 3. Verification status

- **Automated CI:** [Run #45 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50224688823). The build, correctness tests, bounded benchmark, and artifact upload passed on the GitHub-hosted Ubuntu runner.
- **Correctness result:** 10/10 test groups passed across all six algorithms.
- **Smoke benchmark output:** raw and summary CSV files were preserved in the `week2-smoke-benchmark` workflow artifact (30-day retention).
- **Local Windows build and tests:** pending at the end of Week 2; subsequently completed on 24 December 2026 (see Week 3 report and Test Evidence).
- **Bounded benchmark smoke test:** completed in the Week 2 GitHub Actions run linked above; raw and summary CSVs were preserved in the `week2-smoke-benchmark` artifact. The full 480-trial benchmark is a separate experiment documented below.
- **Full 480-trial safe benchmark:** completed successfully in [GitHub Actions run #1](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513). The workflow verified 480 raw trials, 96 summary groups, six algorithms, four input distributions, four sizes (100, 250, 500, 1,000), and five repetitions per combination. Random seed: `1797568923`.
- **Benchmark CSV evidence:** [Download the raw and summary CSV artifact](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243) (90-day retention).
- **100,000+ record CSV/log workload and resource measurements:** Not completed in this reporting period.

The expanded unit-test summary was confirmed by GitHub Actions: 10/10 test groups passed across six algorithms. This statement describes the Week 2 reporting-period status. Subsequent local Windows/MSYS2 verification was completed on 24 December 2026; see the later Week 3 report and [Test and Build Evidence](TEST%20EVIDENCE.md).

## 4. Next week's plan

1. Analyze the completed 480-trial benchmark using the raw and summary CSV files; compare comparison counts, moves, and median CPU times across distributions and sizes. Record limitations of the GitHub-hosted runner.
2. Design and implement the realistic CSV/log record workload with at least 100,000 records, a documented sorting key, and correctness/preservation checks.
3. Measure wall-clock time, peak memory, and I/O for the realistic workload using a documented method and environment.
4. Read the selected peer-reviewed paper and conduct the planned empirical check without claiming to reproduce an algorithm that is not implemented.
5. Analyze actual measurements, including at least one ranking reversal if the collected data supports it. Do not invent a reversal.

## 5. Self-review

The main improvement in Week 2 is stronger correctness assurance: benchmark results are now checked against a reference output rather than relying only on the fact that the result appears sorted. The remaining major challenges are collecting the full benchmark dataset and implementing the realistic record-level workload. These will be addressed in Week 3, with raw evidence retained in the repository.


## Individual teach-back — student completion required

Before course submission, the student must answer these prompts in their own words, based on the actual code and evidence:

1. Explain one correctness improvement made to the benchmark and how the reference output detects lost or duplicated values.
2. Explain why the full six-algorithm benchmark is capped at n=1,000 and how the 480-trial matrix is structured.
3. Identify one result or assumption that was checked independently rather than accepted from AI output.

Do not submit these prompts as completed answers. Add the student's own explanation and verify it against the source and CI artifact.
