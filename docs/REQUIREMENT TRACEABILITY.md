# Requirement Traceability Matrix — Rubric Alignment

**Basis:** DSA Final Project - Assessment Rubric (LLM-Era Edition), supplied on 2 January 2027, together with the project's documented Final-Round requirements.  
**Purpose:** Connect each rubric criterion to repository evidence and identify work still requiring verification. Statuses below are documentary findings, not a claim of final marks.

## A. Rubric components

| Component | Points | Criterion | Repository evidence | Current status |
|---|---:|---|---|---|
| A. Weekly reports | 30 | A1 real progress (2.0), A2 own-words teach-back (2.5), A3 critical AI use (1.5), A4 syllabus linkage (1.0), A5 completeness/timeliness (0.5) per week | Four weekly reports, dated commits, test/benchmark artifacts, individual explanations, AI log | Final audit required: check all four reports, individual teach-back sections, dates, links, and actual student reflection |
| B. Final product | 25 | B1 correctness/completeness (8), B2 implementation/complexity (7), B3 experiments/tests/evidence (6), B4 code/docs/repository (4) | `src/`, `Makefile`, `docs/COMPLEXITY ANALYSIS.md`, benchmark CSVs, test and workload evidence | Six algorithms and experiment infrastructure documented; measured complexity discussion and stale-document cleanup remain |
| C. Syllabus alignment | 10 | C1 mapped concepts (5), C2 terminology/techniques (3), C3 appropriate depth (2) | Sorting Lab mapping in Appendix A; Self-Explanation and complexity notes | Explicitly map and explain best/average/worst case, stability, Quick Sort pivot/partition, and comparison counting |
| D. Individual oral defense & live modification | 30 | D1 code walkthrough (8), D2 live modification (10), D3 concepts/syllabus (8), D4 trade-offs/AI critique (4) | `docs/ORAL DEFENSE.md`, source and test suite | Preparation material exists; actual unaided competence must be demonstrated by the student |
| E. AI transparency & reflection | 5 | E1 AI log quality (3), E2 reflection (2) | `docs/AI USAGE_LOG.md` | Log exists; student must review entries and add a specific reflection in their own words |

## B. Sorting Lab syllabus mapping

Appendix A maps this project to **Sorting (L3–L4)** and **Complexity (L2)**. Required concepts:
- Best, average, and worst cases.
- Stability.
- Quick Sort partition and pivot choice.
- Comparison counting.

Appendix B's SORT question family also includes hand-tracing a sort, explaining worst-case inputs using the project's measurements, identifying stability from code, and live changes to pivot selection, sort direction, or a secondary key.

## C. Verified technical evidence

| Requirement / claim | Implementation or evidence | Current status |
|---|---|---|
| Six algorithms | Insertion, Selection, Bubble with early exit, Quick (median-of-three, three-way partition), Merge, Heap; see root README and `src/sorting_algorithms.c` | Implemented; rebuild and rerun tests from clean checkout before final submission |
| Week 2 benchmark | `docs/WEEK3_BENCHMARK_ANALYSIS.md`: 480 raw trials, 96 summary groups, five repetitions per cell | Documented with a preserved GitHub Actions artifact link |
| Ranking reversal | At n=1,000, Quick is faster than Merge on random and duplicate-heavy inputs; Merge is faster on nearly-sorted and reverse-sorted inputs in the recorded run | Measured, environment-specific result; do not generalize |
| Revised Windows record workload | `evidence/week-3/windows/week3-final-15col.raw.csv` and `week3-final-15col.summary.csv`; 100,000 records, seed 20261222, five runs per Quick/Merge/Heap, 15-column schema | Present on main |
| Independent output validation | `evidence/week-3/windows/output-validation-15runs.csv` and `validation-report-15runs.txt` | 15/15 PASS; each file has 100,000 rows, zero duplicate/missing/unknown IDs and content mismatches, expected ordering |
| Complexity analysis | `docs/COMPLEXITY ANALYSIS.md` | Theoretical bounds and counter conventions documented; measured discussion needs completion |
| Workload caveats | Workload analysis and raw/summary CSVs | Synthetic dataset; process-wide high-water RSS; logical file-byte counts must be disclosed |

## D. Outstanding work

1. Complete measured complexity discussion using preserved benchmark data, keeping CPU-time benchmark and CSV workload wall-clock results separate.
2. Reconcile every requirement in the assignment brief with implementation and evidence.
3. Check the completeness and consistency of all four weekly reports and their individual teach-back sections.
4. Update any remaining stale documentation and verify all links.
5. Have the student review the AI log and write the reflection in their own words.
6. Practice the 12–15 minute unaided oral defense and live modification. The rubric sets a defense floor of 12/30; a polished repository cannot replace this.
7. Perform a clean-checkout build/test and final repository audit.

## E. Evidence policy

A source file proves implementation, not successful execution. A benchmark plan does not prove measurements were collected. Only report test results, benchmark values, screenshots, and conclusions supported by preserved outputs. Do not fabricate commit history, work time, datasets, or student explanations.
