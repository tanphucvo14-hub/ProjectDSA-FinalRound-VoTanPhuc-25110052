# Week 4 Execution Plan

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Planning period:** 25–31 December 2026  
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
| Fri, 25 Dec | Complete independent validation of the revised 100,000-record Windows workload; inspect all 15 outputs | Per-file validation CSV and validation report | Commit the actual validation script/results only after all checks run; disclose any failed output |
| Sat, 26 Dec | Review the raw 15-column schema, summary calculations, and operation-counter definitions | Schema note and reviewed raw/summary evidence | Check 15 header fields, 15 measurements, five runs per algorithm, and consistency with `SortStats`; commit verified documentation |
| Sun, 27 Dec | Audit workload resource measurements and limitations | Updated workload analysis covering process RSS and logical I/O | Verify every claim against source and CSV; commit the analysis correction |
| Mon, 28 Dec | Revisit the selected research paper and identify the exact claim relevant to the project | Paper-claim verification note with citation and method | Confirm the claim from the paper itself; do not imply the project reproduces Introsort |
| Tue, 29 Dec | Compare theoretical complexity with measured comparisons/moves and the Knuth discussion | Revised complexity/empirical comparison section | Reconcile counter definitions with implementation; commit after checking calculations |
| Wed, 30 Dec | Audit requirement traceability, Self-Explanation, AI Usage Log, and oral-defense notes | Consistent documentation set and defense outline | Cross-check each statement against source, test output, and evidence; commit the reviewed set |
| Thu, 31 Dec | Rebuild from a clean checkout and perform final submission audit | Final checklist, working evidence links, and course-site Markdown | Run build/tests; verify repository links and disclose anything still pending; commit only actual final corrections |

## Daily progress record

Complete each row after the work is actually performed. Do not pre-fill future outcomes.

| Date | Actual work completed | Evidence / commit link | Blocker or next action |
|---|---|---|---|
| 25 Dec | Pending | Pending | Pending |
| 26 Dec | Pending | Pending | Pending |
| 27 Dec | Pending | Pending | Pending |
| 28 Dec | Pending | Pending | Pending |
| 29 Dec | Pending | Pending | Pending |
| 30 Dec | Pending | Pending | Pending |
| 31 Dec | Pending | Pending | Pending |

## Acceptance criteria

- The 100,000-record raw CSV contains exactly 15 columns and exports comparison and move counters.
- At least five repetitions are available for each of Quick, Merge, and Heap Sort.
- All output files are independently checked for row count, unique IDs, ordering, and full record preservation.
- Build and unit tests pass on a clean checkout.
- Week 4 report and repository status distinguish completed, pending, and limited requirements honestly.
- The commit history reflects real work as it is completed; timestamps are never altered.
