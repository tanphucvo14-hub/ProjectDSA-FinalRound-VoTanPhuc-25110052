# Week 4 Execution Plan

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Planning period:** 28 December 2026 – 3 January 2027  
**Purpose:** Make progress observable through small, meaningful, verifiable daily deliverables.

## Execution rules

1. Work on the local project and commit/push each completed, tested unit of work on the day it is completed.
2. Do not create empty or cosmetic commits to manufacture activity. A commit must represent a real change.
3. If a planned task is not completed, record it as incomplete and move it forward transparently.
4. Preserve raw CSV outputs exactly as generated. Keep raw measurements separate from analysis.
5. Record command, seed, compiler, operating system, and validation result for every workload run.
6. Update the AI Usage Log when AI assistance is used. The student reviews and understands all submitted code and explanations.
7. If work cannot be completed on a planned day, report the actual status; never backdate a commit or invent work.

## Day-by-day plan

| Date | Work package | Expected deliverable | Verification / commit point |
|---|---|---|---|
| Mon, 28 Dec | Verify the selected Musser paper's bibliographic record, abstract claim, and relevance to this project | Updated source-verification note in `research/Selected Paper.md` | Confirm the claim from the publisher record and paper; distinguish Musser's historical result from this project's measurements; completed in the 28 Dec commit |
| Tue, 29 Dec | Finalize independent validation evidence for the revised 100,000-record Windows workload | Per-file validation CSV and validation report for all 15 generated outputs | Verify 100,000 rows, unique IDs, ascending order, and full record preservation; upload the actual results and commit |
| Wed, 30 Dec | Audit workload resource measurements and limitations | Updated analysis of process RSS, logical I/O, and phase timing | Completed; see `WEEK3_RECORD_WORKLOAD_ANALYSIS.md`. The independent 15-output validation was also completed and committed on 30 Dec. |
| Thu, 31 Dec | Compare theoretical complexity with measured comparisons and moves, including the Knuth discussion | Revised complexity / empirical comparison section | Measured Week 2 and Week 3 sections were consolidated on 2 Jan from preserved artifacts. Exact page-level Knuth counter-definition alignment remains a student verification task. |
| Fri, 1 Jan | Review dataset provenance and the synthetic-workload limitation against the project rubric | Dataset provenance and rubric-gap note | Synthetic data limitation is documented. Student must check the original assignment brief to determine whether external openly licensed data is mandatory. |
| Sat, 2 Jan | Audit requirement traceability, Self-Explanation, AI Usage Log, and oral-defense notes | Consistent documentation set and defense outline | Repository audit and documentation reconciliation completed; student-authored reflection and unaided defense practice remain open. |
| Sun, 3 Jan | Rebuild from a clean checkout and perform final submission audit | Final checklist, working evidence links, and course-site Markdown | Run build/tests; verify repository links and disclose anything still pending; commit only actual final corrections |

## Daily progress record

Complete each row after the work is actually performed. Do not pre-fill future outcomes.

| Date | Actual work completed | Evidence / commit link | Blocker or next action |
|---|---|---|---|
| 28 Dec | Verified the selected paper's bibliographic metadata, the abstract's 2–5× historical comparison, and the Introsort depth-limit / Heap Sort fallback claim. Clarified that this project does not implement Introsort and that its own ratio analysis remains pending. | [Selected paper verification](../research/Selected%20Paper.md) — included in the 28 Dec commit | Analyze the project's own preserved measurements separately; do not claim replication |
| 29 Dec | No separately verifiable deliverable was identified in the repository history for this date; do not infer work from neighboring commits. | Not independently evidenced | Catch-up validation was completed 30 Dec; this date is not backfilled. |
| 30 Dec | Audited workload measurement definitions and limitations; completed independent validation of all 15 revised Windows output files. | [Workload analysis](WEEK3_RECORD_WORKLOAD_ANALYSIS.md), [validation CSV](../evidence/week-3/windows/output-validation-15runs.csv), and [validation report](../evidence/week-3/windows/validation-report-15runs.txt) | 15/15 PASS; independent validation is distinct from the program's internal `validated=true` flag. |
| 31 Dec | No separately verifiable repository deliverable is claimed for this date. The measured comparison was consolidated during the 2 Jan catch-up audit. | See `COMPLEXITY ANALYSIS.md` and `FINAL ANALYSIS.md` (2 Jan updates) | Exact Knuth page/definition check remains open. |
| 1 Jan | No separately verifiable repository deliverable is claimed for this date. | Not independently evidenced | Dataset requirement needs student confirmation against the original assignment brief. |
| 2 Jan | Rubric-readiness audit; corrected stale validation and workload statements; updated traceability, final analysis, test evidence, AI log, README, and defense preparation; added a Week 4 status report. | Commits on `main`; see repository history and `WEEK4_REPORT.md` | Student review, personal reflection, clean-checkout build, and unaided defense practice remain open. |
| 3 Jan | Planned final clean-checkout verification and submission audit; not yet completed as of this update. | Pending | Record actual output only after running the commands. |

## Acceptance criteria

- The 100,000-record raw CSV contains exactly 15 columns and exports comparison and move counters.
- At least five repetitions are available for each of Quick, Merge, and Heap Sort.
- All revised Windows output files are independently checked for row count, unique IDs, ordering, and full record preservation, with the validation evidence committed.
- Build and unit tests pass on a clean checkout.
- Week 4 report and repository status distinguish completed, pending, and limited requirements honestly.
- The commit history reflects real work as it is completed; timestamps are never altered.


## Catch-up and status clarification — 2 January 2027

The independent validation task originally planned for 29 December was completed on 30 December. The revised 15-output Windows validation evidence is committed in `evidence/week-3/windows/`: `output-validation-15runs.csv` and `validation-report-15runs.txt`, with 15/15 PASS. This supersedes the earlier plan text that described independent validation as pending.

On 2 January, the work was consolidated into a rubric-readiness audit because the oral defense/reporting date is 4 January. The repository audit identified stale documentation and created `docs/RUBRIC_READINESS_AUDIT.md`; updated traceability, oral-defense, and Week 3 evidence documentation; and added this activity to the AI Usage Log. The measured Week 2/Week 3 analysis was also consolidated. This is a catch-up audit, not a claim that every planned Day 3/Day 4 item is complete.

**Still required before the defense:** verify the measured complexity discussion and Knuth counter definitions; verify all four weekly reports and individual teach-back sections; perform a clean-checkout build/test; review AI-log accuracy and add the student's own reflection; practice the unaided live modification and code walkthrough.


The measured discussion is now populated in `docs/COMPLEXITY ANALYSIS.md` and `docs/FINAL ANALYSIS.md` using the preserved Week 2 and Week 3 data. A project-specific ten-question practice set is available in `docs/DEFENSE_QA.md`. These documents still require the student's own review and unaided practice; they do not constitute a completed defense.
