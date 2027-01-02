# Week 4 Progress Report — Catch-up and Defense Readiness

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Course:** Data Structures and Algorithms  
**Reporting period:** 28 December 2026 – 3 January 2027  
**Status updated:** 2 January 2027

> This is a factual repository status report. It does not replace the course-site submission or the student's own teach-back/reflection. No working hours are inferred from commit timestamps.

## 1. Actual work and evidence

### 28 December — Selected-paper source verification

Reviewed the selected Musser paper's bibliographic metadata and the historical Heap Sort / Quick Sort comparison. Clarified that the project implements separate Quick Sort and Heap Sort algorithms and does not implement or reproduce Introsort.

Evidence: [Selected Paper](../research/Selected%20Paper.md).

### 29 December — No separate deliverable claimed

No distinct repository deliverable is independently evidenced for this date. The validation work was completed on 30 December and is recorded on that date; no activity is backdated.

### 30 December — Workload resource audit and independent validation

Reviewed the record-workload measurement definitions, including read/sort/write/total timing boundaries, process-lifetime peak RSS, logical file-byte accounting, and the scope of Merge Sort's auxiliary allocation.

Completed independent validation of all 15 output CSVs from the revised 100,000-record Windows workload:
- Five outputs each for Quick, Merge, and Heap Sort.
- 100,000 rows in every output.
- Zero duplicate IDs, missing IDs, unknown IDs, and content mismatches.
- Timestamp ascending and ID tie-break ordering passed.
- Overall result: **15/15 PASS**.

Evidence: [Workload analysis](WEEK3_RECORD_WORKLOAD_ANALYSIS.md), [validation CSV](../evidence/week-3/windows/output-validation-15runs.csv), and [validation report](../evidence/week-3/windows/validation-report-15runs.txt).

### 31 December – 1 January — No separate deliverables claimed

No separate repository deliverable is claimed for these dates. The project does not infer work or hours from adjacent commit activity.

### 2 January — Rubric and repository catch-up audit

Compared the supplied assessment rubric with the repository. Updated the README, requirement traceability, complexity and final experimental analysis, Week 2/Week 3 evidence wording, AI usage log, test-evidence index, Week 4 plan, and oral-defense materials. Added a ten-question project-specific self-quiz.

The current main branch passed GitHub Actions [run #187](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/53227313661), which ran the hosted build, correctness tests, bounded benchmark smoke test, and 100,000-record workload. This is hosted Ubuntu evidence, not a fresh local Windows run. Later commits after #187 are documentation-only.

## 2. Current technical status

| Area | Status | Evidence / limitation |
|---|---|---|
| Six sorting algorithms | Implemented | src/sorting_algorithms.c; clean-checkout verification still recommended |
| Week 2 benchmark | Completed | 480 raw trials, 96 summary groups, 5 repetitions per cell |
| Ranking reversal | Documented | Quick/Merge ranking changes across input distributions at n=1,000 |
| 100,000-record workload | Implemented and measured | Synthetic CSV records; indirect sorting of record IDs |
| Revised Windows workload | Completed | 15 raw measurements, 5 per algorithm, 15-column schema |
| Independent output validation | Completed | 15/15 PASS |
| Hosted CI | Passed on current main | [Run #168](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/53226885745) |
| Complexity discussion | Documented | Week 2 CPU-time and Week 3 wall-clock results kept separate |
| Knuth comparison | Partially complete | Student must verify exact edition/page and align operation-count definitions |
| Dataset provenance | Limitation remains | Current 100,000 records are synthetic; check whether the assignment mandates external openly licensed data |
| Local clean-checkout verification | Outstanding | Historical local Windows run exists; perform a fresh clean-checkout run before defense |
| Oral defense/live modification | Outstanding | Practice must be completed by the student without AI |
| AI reflection and weekly teach-back | Outstanding | Must be written/reviewed by the student in their own words |

## 3. Measurement conclusions

The Week 2 integer-array benchmark uses CPU time measured with C clock(). The Week 3 CSV workload uses wall-clock phase measurements and includes file reading and writing. These metrics are not directly interchangeable.

For the revised Windows CSV workload, median total wall times were 147.8251 ms (Quick), 148.9185 ms (Merge), and 151.6151 ms (Heap). Median sort-phase times were 8.4832 ms, 8.9573 ms, and 9.6838 ms respectively. Merge recorded fewer comparisons and moves, while Quick recorded the lowest median sort and total wall time in this specific workload.

The records are synthetic. process_peak_rss_kb is a process-lifetime high-water mark across sequential runs, not isolated per-algorithm peak memory. Input/output byte counts are logical file sizes, not physical disk-I/O counters. These limitations are disclosed in the analysis.

## 4. AI usage disclosure

AI assistance was used to inspect the repository, identify stale or contradictory documentation, analyze preserved benchmark data, prepare validation documentation, update requirement traceability, and draft defense practice material. The student supplied the historical local Windows terminal results and is responsible for checking all changes, understanding the source, and verifying every claim.

AI-generated wording is not a substitute for the student's own teach-back or reflection. The student must write the personal reflection in their own words and be able to explain the AI-assisted changes during the defense.

## 5. Student completion items before submission

- [ ] Enter actual working time from personal records; do not estimate from commit timestamps.
- [ ] Review and rewrite each weekly teach-back in the student's own words.
- [ ] Add a specific personal AI-use reflection: what was useful, what was wrong/risky, what was independently checked, and what was learned.
- [ ] Check the original assignment brief to confirm whether an external openly licensed dataset is mandatory.
- [ ] Verify the exact Knuth reference and page/section; do not claim counter equivalence without matching definitions.
- [ ] Perform a fresh clean-checkout build and test; retain actual terminal output.
- [ ] Practice the 12–15 minute oral defense and at least one live code modification without AI or web search.
- [ ] Verify all links and submit the required Markdown through the course website.

## 6. Next actions for 3 January

1. Perform a clean-checkout build and run make test (or the documented equivalent).
2. Verify the current main-branch evidence links and inspect the final report set.
3. Complete only the corrections supported by actual test output or source evidence.
4. Reserve the remaining preparation time for unaided oral-defense and live-modification practice.

## 7. Week 4 teach-back — student must complete in own words

The rubric's Week 4 individual section expects self-quiz answers, a realistic statement of what would be changed with two more weeks, and a mapping of requirements to code locations. The repository supplies prompts and references, but the student must write and verify the answers personally.

- **Self-quiz:** review each question in [DEFENSE_QA.md](DEFENSE_QA.md), correct any inaccuracies, and answer without reading the reference answer.
- **Two more weeks:** explain what would be prioritized (for example, dataset provenance if required, isolated memory measurement, additional adversarial tests, or deeper research comparison) and justify the order. Select only changes the student can explain.
- **Requirement map:** use [REQUIREMENT TRACEABILITY.md](REQUIREMENT%20TRACEABILITY.md) and add a short verbal explanation of how each requirement maps to the relevant source file, test, report, or evidence artifact.
- **Hardest issue:** identify the most difficult actual bug or dead end, how it was found, what evidence confirmed the fix, and what would be done differently.

No first-person student reflection has been fabricated in this report.
