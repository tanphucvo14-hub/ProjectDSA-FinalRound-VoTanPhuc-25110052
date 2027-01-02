# Rubric Readiness Audit — 2 January 2027

**Project:** Sorting Algorithm Laboratory — Final Round  
**Basis:** DSA Final Project - Assessment Rubric (LLM-Era Edition), supplied by the student on 2 January 2027.  
**Audit scope:** Repository documentation and evidence visible on the GitHub `main` branch. This is a documentary audit, not a fresh local build or test run.

## 1. Rubric score structure

| Component | Weight | Evidence expected | Current audit finding |
|---|---:|---|---|
| A. Weekly reports | 30 | Four dated weekly reports, incremental evidence, individual teach-back, AI verification, syllabus linkage | Week 2 and Week 3 repository reports exist; Week 4 status report was added on 2 January. Week 1 file is explicitly a supplementary technical snapshot, not the official course-site report. Verify course-site submissions and complete own-words teach-back sections. |
| B. Final product | 25 | Correctness/completeness, implementation and derived complexity, reproducible experiments, code quality and repository | Six algorithms and test/benchmark infrastructure exist. The 100,000-record workload is independently validated on Windows. Documentation has been reconciled on 2 January; original assignment brief still needs checking for any external dataset/provenance requirement. |
| C. Syllabus alignment | 10 | Explicit mapping to sorting and complexity concepts, correct terminology, explainable implementation | The project maps to Sorting L3–L4 and Complexity L2. The mapping and teach-back should explicitly cover best/average/worst cases, stability, Quick Sort pivot/partition, and comparison counting. |
| D. Individual oral defense and live modification | 30 | 12–15 minute individual interview; code walkthrough, unaided modification, closed-book concepts, AI critique | Preparation notes and a ten-question project-specific self-quiz now exist. Readiness is not proven by documents; student must practice unaided code tracing and live changes. |
| E. AI transparency and reflection | 5 | Complete log across four weeks and specific reflection | AI log exists and now includes the 2 January audit entry. Student-authored reflection and final accuracy review remain outstanding. |

## 2. Sorting-lab syllabus alignment

Appendix A maps Sorting Lab to:
- Sorting (L3–L4)
- Complexity (L2)
- Best, average, and worst cases
- Stability
- Quick Sort partition and pivot choice
- Comparison counting

The Appendix B SORT question family includes hand-tracing a sort, explaining worst-case inputs using the project's own measurements, identifying stability from code, and live changes such as changing pivot selection, sorting descending, or adding a second key while preserving stability.

## 3. Verified repository evidence

| Item | Evidence observed | Audit status |
|---|---|---|
| Six algorithms | Root README lists Insertion, Selection, Bubble (early exit), Quick (median-of-three, three-way), Merge, Heap | Documented; source and tests should be rechecked locally before defense |
| Week 2 benchmark matrix | `docs/WEEK3_BENCHMARK_ANALYSIS.md` reports 480 raw trials and 96 summary groups, 5 repetitions per cell | Existing analysis; source artifact links are documented |
| Ranking reversal | Week 2 analysis reports Quick faster on random and duplicate-heavy n=1,000, Merge faster on nearly-sorted and reverse-sorted n=1,000 | Existing measured example; explain as environment-specific |
| 100,000-record Windows workload | `evidence/week-3/windows/week3-final-15col.raw.csv` and summary CSV; 15 raw measurements, five per Quick/Merge/Heap | Present on main |
| Independent Windows output validation | `output-validation-15runs.csv` and `validation-report-15runs.txt`; 15 files, each 100,000 rows, zero duplicate/missing/unknown IDs or content mismatches, sorted order PASS | Present on main; 15/15 PASS |
| Workload measurement caveats | Synthetic records; process-wide high-water RSS; logical file-byte counts | Must remain explicit in the report |
| Complexity and Knuth | `docs/COMPLEXITY_ANALYSIS.md` contains theoretical bounds, counter definitions, and measured Week 2/Week 3 discussion; a page-specific Knuth accounting comparison still needs student verification | Incomplete documentation |
| Oral defense | `docs/ORAL DEFENSE.md` and `docs/DEFENSE_QA.md` describe the implemented synthetic CSV workload and its limitations | Documentation updated; unaided student practice remains outstanding |
| AI log | `docs/AI_USAGE_LOG.md` contains dated development entries and student verification responsibilities | Current audit entry added; student reflection remains outstanding |

## 4. Corrections required before submission

1. Completed: reconciled stale statements about the revised Windows 15-output validation; all 15 outputs passed independent checks.
2. Completed: updated oral-defense notes and added a ten-question project-specific self-quiz.
3. Completed: updated requirement traceability against the supplied rubric.
4. Completed: populated measured complexity discussion from preserved data, keeping Week 2 CPU time separate from Week 3 wall-clock workload measurements. Student must still verify exact Knuth source/page and operation-count definitions.
5. Partially complete: Week 4 status report and rubric-specific teach-back prompts added; Week 2/Week 3 reports exist. The Week 1 repository file is only a supplementary technical snapshot, not proof of the course-site report. Student must verify course-site submissions, add the required Week 1 handwritten 5–8 element trace if not already submitted, and write all own-words teach-back sections and actual working-time statements.
6. Outstanding: confirm and document the Week 3 optimization attempt required by the rubric (what was changed or rejected, and what measurements justified the decision); then perform unaided defense and live-modification practice. The rubric awards 30 points to D and imposes a 12/30 defense floor.
7. Outstanding: student must confirm a concrete Week 2 example where AI output was wrong/incomplete/changed and how it was found; the log now records a Week 4 validation-provenance correction. Student must write the reflection in their own words.

## 5. Evidence integrity and limitations

- The 15/15 validation result is based on the committed validation CSV/report. It does not establish benchmark speed or prove one algorithm is universally faster.
- The local Windows workload uses generated synthetic records. Do not call this an externally sourced real-world or openly licensed dataset.
- `process_peak_rss_kb` is a process-lifetime high-water mark across sequential runs, not an isolated per-algorithm peak.
- Input/output byte counts are logical CSV file sizes, not physical disk-I/O counters.
- A document being present does not prove that the student can explain it. The defense must be unaided.
- This audit does not claim that the project is 100% complete. Items above remain open until their evidence and student understanding are checked.
