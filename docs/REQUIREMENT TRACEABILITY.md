# Requirement Traceability Matrix

**Purpose:** Map each published Final-Round requirement to implementation, evidence, and remaining work. This matrix reflects the project README and the deliverables excerpt supplied by the student. The separate grading rubric at `final_project/README.md` was not present in this repository when this audit was performed; rubric-specific weights must be added when that source is provided.

## A. Final-Round technical requirements

| ID | Requirement | Implementation / location | Verification evidence | Status |
|---|---|---|---|---|
| R1 | Six algorithms: Insertion, Selection, Bubble (early exit), Quick, Merge, Heap | `src/sorting_algorithms.c/.h` | [Successful GitHub Actions run #8](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48553348202) | Implemented; CI test step passed |
| R2 | Four input classes and sizes 100, 1k, 10k, 100k | `src/data_generator.c`, `src/benchmark.c` | CI smoke test passed up to n=1,000; full CSV pending | Implemented; full matrix not yet run |
| R3 | At least five trials per experiment cell; median/min/max | `src/benchmark.c` creates raw CSV and `.summary.csv` | CI smoke benchmark passed; full CSV and summary pending | Implemented; full required matrix not yet run |
| R4 | One peer-reviewed paper and verification of one empirical claim | `research/selected_paper.md` | Citation and proposed reproducible experiment | Paper selected; experiment pending |
| R5 | Realistic workload of at least 100,000 CSV/log records; wall-clock, peak memory, I/O | `src/record_workload.c`; 15-column raw CSV includes phase timings, process peak RSS, logical I/O bytes, comparisons, moves, and validation | [CI run #126](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109), [committed raw CSVs](../evidence/week-3/ci/), [artifact](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772) | Hosted synthetic workload verified; local Windows rerun on revised source pending; real/open dataset provenance and isolated per-algorithm RSS remain limitations |
| R6 | Complexity analysis and measured constant-factor / operation-count comparison, including Knuth | `docs/COMPLEXITY_ANALYSIS.md` | Completed analysis plus measured data | Theory documented; empirical comparison pending |
| R7 | Identify and explain at least one ranking reversal across input types | `docs/FINAL_ANALYSIS.md` (to be completed) | Derived from measured summary CSV | Pending data |

## B. Submission deliverables

| Deliverable | Location | Evidence / acceptance condition | Status |
|---|---|---|---|
| Source code | `src/` | Builds with documented compiler | Implemented; CI/local run pending |
| Build/run instructions | Root `README.md`, `Makefile` | Commands work on target machine | Documented; local verification pending |
| Problem restatement | `docs/SELF_EXPLANATION.md` | Scope and constraints accurately restated | Drafted |
| Design | `docs/SYSTEM_DESIGN.md` | Design matches actual implementation and flags missing modules | Existing design; update needed after workload implementation |
| First-Round continuation summary | `docs/SELF_EXPLANATION.md`, `docs/IMPLEMENTATION_NOTES.md` | Differences and inherited parts explained | Drafted |
| Self-Explanation for every requirement | `docs/SELF_EXPLANATION.md` | Every R-ID answered: what, why, how verified, limitation | Drafted; student must review and personalize |
| Complexity analysis | `docs/COMPLEXITY_ANALYSIS.md` | Best/average/worst time and space for actual variants; Knuth comparison | Theory draft; measured discussion pending |
| Test evidence | `docs/TEST_EVIDENCE.md` | Actual terminal output / CI run URL, no fabricated PASS | Pending successful run |
| Research references | `research/selected_paper.md` | Peer-reviewed citation, DOI, claim, test protocol | Selected; empirical verification pending |
| AI Usage Log | `docs/AI_USAGE_LOG.md` | Honest record of AI support and student verification | Drafted; student must validate |
| Oral/live defense readiness | `docs/ORAL_DEFENSE.md` | Student can explain design, complexity, tests, results, limitations | Preparation guide drafted |

## C. Critical gaps before submission

1. Implement the CSV/log record workload and measure wall-clock time, peak memory, and I/O on the student's Windows environment.
2. Run the automated build and correctness tests; save the actual output and CI run URL.
3. Run the benchmark in manageable stages, then the required full matrix if feasible. Preserve raw and summary CSVs.
4. Analyze the actual measurements, including at least one observed ranking reversal. Do not invent a reversal.
5. Verify the selected paper's empirical claim with a clearly stated comparison and limitations.
6. Obtain and inspect the official `final_project/README.md` rubric; this repository did not contain that file at audit time.
7. Student must read, understand, and be able to explain every submitted code and report section.

## D. Evidence policy

A source file proves that a feature was implemented; it does not prove that the feature ran correctly. A benchmark design proves planned coverage; it does not prove that measurements were collected. Only attach PASS labels, measured values, screenshots, and conclusions after the corresponding command or experiment has actually completed.
