# AI Usage Log

This log records AI assistance used during development. The student should review each entry, correct anything that is inaccurate, and add dates/details from their own work. Do not claim that AI-generated code was independently authored.

| Activity | AI assistance | Student responsibility / verification |
|---|---|---|
| Project planning and repository documentation | Helped organize the First-Round continuation plan, system design, and progress-report structure | Review requirements, confirm repository contents, and own the final design decisions |
| C implementation | Generated and revised portions of the six-algorithm source structure, benchmark runner, test runner, and data utilities | Read every function, compile locally, test edge cases, understand counters and complexity, and correct defects |
| Debugging | Helped diagnose PowerShell's current-directory executable invocation and identify code-level risks such as uncounted pivot comparisons and unchecked Merge Sort allocation failure | Reproduce issues locally and confirm each fix through compiler output and tests |
| Benchmark design | Helped design repeated trials, raw CSV output, median/minimum/maximum summaries, and a bounded smoke-test mode | Run experiments on the target machine, preserve raw data, document environment, and interpret results independently |
| Research planning | Helped locate bibliographic information for Musser's paper and formulate a possible empirical comparison | Read the paper, verify the selected claim, conduct the experiment, and cite the source accurately |
| Technical writing | Helped draft requirement mapping, self-explanation, complexity notes, and defense preparation | Rewrite/confirm explanations in the student's own understanding and ensure all statements match actual implementation/evidence |
| Week 3 benchmark analysis (2026-12-22) | Retrieved and analyzed the preserved Week 2 GitHub Actions artifact; calculated row coverage, per-algorithm metrics, runtime rankings, ranking reversals, and contextual Heap/Quick ratios; drafted the initial analysis and execution-plan documents | Independently inspect the raw and summary CSVs, verify calculations, understand the CPU-time and counter limitations, and revise conclusions before submission |
| Week 3 record workload implementation and validation (2026-12-22) | Assisted with the C implementation design for a deterministic 100,000-record CSV workload, indirect record sorting, phase timing, file-byte accounting, process RSS capture, CI integration, and analysis of the uploaded CI artifact | Review the full C source, understand why this is indirect sorting, verify all record fields and outputs, reproduce the run locally, and explain measurement limitations during defense |
| Week 3 three-seed artifact analysis and documentation (2026-12-23) | Downloaded and inspected the latest CI artifact; pooled 27 raw measurements across three seeds; checked all 27 output CSVs for row count, unique IDs, ordering, and record preservation; updated the workload analysis, progress report, evidence index, and self-explanation to disclose the synthetic-dataset and measurement limitations | Recheck the raw artifact and calculations, verify the linked workflow/artifact, review every documentation change, confirm rubric interpretation, and perform local Windows/MinGW reproduction |
| Local Windows reproduction and evidence documentation (2026-12-23) | Guided the student through direct GCC compilation because GNU Make was unavailable in PowerShell; interpreted the supplied 10/10 unit-test output and 100,000-record workload metrics; prepared the Windows raw/summary evidence, independent 9/9 validation table, validation report, evidence index, progress report, and workload analysis in GitHub | Student ran the compiler, tests, workload, and independent PowerShell checks and supplied terminal output. Student must review committed evidence, capture screenshots only if required and actually taken, verify local environment details, and understand all results |

| Week 3 CSV schema correction and CI verification (2026-12-24) | Identified that the previous 14-column raw workload CSV omitted the `comparisons` and `moves` counters already returned by `SortStats`; updated the raw writer to a 15-column schema, triggered CI, inspected the new artifact, and preserved the three raw CSV files in the repository | Student must review the schema and implementation, rerun the revised workload locally on Windows, verify all 15 fields and output preservation, and understand the operation-count conventions |

## AI-use boundaries

1. AI assistance is disclosed rather than hidden.
2. AI-generated code is not treated as correct merely because it compiles or looks plausible.
3. The student must run tests, inspect results, and understand the code before submission.
4. No benchmark result, test PASS, research verification, or workload metric may be fabricated.
5. The final submitted explanation must reflect the student's own understanding and comply with the instructor's Academic Integrity & AI Usage Policy.

## Student completion record

- [ ] Review and correct this log.
- [ ] Add the dates and tools actually used, if the course policy requires them.
- [ ] Confirm the final policy interpretation with the course instructions.
- [ ] Be prepared to explain which work was AI-assisted and how it was validated.


| Revised Week 3 Windows rerun and output-validation workflow (2026-12-24) | Assisted with sequencing PowerShell commands, interpreting the revised 15-column raw CSV check, and preparing an independent validation procedure for the 15 generated output files | Student compiled and ran the current source, ran the 10/10 unit-test suite, executed the 100,000-record workload with five repetitions per algorithm, and supplied terminal output. The supplied output confirms 15 raw columns, 15 measurements, zero invalid rows, both operation-counter fields, and 15 generated output files. The independent per-file validation script has been prepared but its execution result has not yet been supplied; do not record the 15 outputs as independently passed until the validation report exists.

| Final Week 3 resubmission evidence update (2026-12-24) | Assisted with checking the resubmission checklist and updating the Week 3 report to link the newly uploaded Windows raw and summary CSV files | Student confirmed the GitHub uploads. The raw CSV was locally inspected: 15 columns, 15 measurements, zero invalid rows, and five measurements each for Quick, Merge, and Heap Sort. The report links to [raw CSV](../evidence/week-3/windows/week3-final-15col.raw.csv) and [summary CSV](../evidence/week-3/windows/week3-final-15col.summary.csv). Independent validation of all 15 generated output files remains pending and is not claimed as passed. Commit updating the Week 3 report: [5b01778](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/5b0177842c6d84e4b98882482f2f6a1a2bd6589c). |
