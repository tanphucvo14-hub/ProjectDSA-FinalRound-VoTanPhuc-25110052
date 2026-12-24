# Week 3 Resubmission Notes

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc (25110052)  
**Purpose:** Address the instructor's Week 3 feedback with an auditable explanation and explicit corrective actions.

## 1. Explanation of the Week 3 commit timeline

The work was not started on 22 December. I confirm that I worked on the project locally on my personal laptop on 21, 22, and 23 December 2026. This included development, debugging, compilation, testing, workload execution, and reviewing generated results. However, I did not consistently commit and push each completed part while working. In particular, I worked locally on 21 December but did not create a corresponding GitHub commit that day. I accumulated changes locally and pushed them in concentrated batches on 22–23 December.

Therefore, the GitHub timestamps show when changes were committed and pushed, not the full timeline of local work. I acknowledge that my commit practice did not give the lecturer a continuous view of progress. I also did not respond promptly and clearly to the lecturer's earlier Week 2 feedback, and I did not demonstrate the requested improvement before the Week 3 submission. I should have communicated the situation and corrected my workflow earlier. This was my responsibility.

I will not alter commit timestamps or invent a day-by-day history. The dates above describe the working days I can confirm; I am not claiming a specific number of hours or assigning unsupported tasks to individual dates. For Week 4, I will use daily deliverables and push meaningful, verified changes as they are completed.

## 2. CSV raw-measurement schema correction

The assignment brief requires raw counts/timings to be preserved as CSV, wall-clock timing, peak-memory information, and I/O measurements. The brief supplied in the course page does not itself enumerate a fixed 15-column header. The instructor's feedback explicitly identifies a 15-column expectation, so the raw workload CSV is being revised to expose the operation counters already returned by the sorting functions.

The revised raw CSV has exactly these 15 columns:

1. `algorithm`
2. `run`
3. `records`
4. `seed`
5. `read_wall_ms`
6. `sort_wall_ms`
7. `write_wall_ms`
8. `total_wall_ms`
9. `input_bytes`
10. `output_bytes`
11. `total_io_bytes`
12. `process_peak_rss_kb`
13. `comparisons`
14. `moves`
15. `validated`

The previous raw file contained 14 columns and did not export `comparisons` or `moves`, even though the sorting API returns these counters in `SortStats`. The revised raw schema records both counters and retains the timing, memory, I/O, reproducibility, and validation fields. The auxiliary-heap estimate is not included in the raw CSV because it is not a measurement of total peak memory. The summary CSV remains a separate derived file.

**Verification status:** source change committed as [45ecb1a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/45ecb1ad6857779a358a65a111ccf6ecf4e893db). The revised Windows run on 24 December 2026 completed with 100,000 records and five repetitions per algorithm. The raw file was independently inspected in PowerShell and confirmed to have 15 columns, 15 measurements, zero rows with validated other than true, and both comparisons and moves fields. Fifteen output files were generated (five each for Quick, Merge, and Heap Sort). Independent per-file verification of row count, ordering, unique IDs, and full record preservation is the remaining local evidence step; do not mark that step complete until its validation report is produced.

## 3. Corrective actions

| Instructor feedback | Corrective action | Acceptance evidence |
|---|---|---|
| Explain why commits were concentrated near submission | This document and the Week 3 report state that work was performed locally first, then pushed in batches; the reporting omission is acknowledged | Explanation is consistent with the known commit history and student account |
| Provide a day-by-day Week 4 plan | Follow [WEEK4_EXECUTION_PLAN.md](WEEK4_EXECUTION_PLAN.md) | Daily deliverables, actual meaningful commits, and evidence links |
| Re-run the 100,000-record workload using the current source and upload raw CSV | Build the revised source, run five repetitions per algorithm, inspect the 15-column header and all rows, preserve outputs and validation | New raw CSV, summary CSV, output-validation report, command log, and CI/local results |
| Continue AI disclosure | Update [AI_USAGE_LOG.md](AI%20USAGE_LOG.md) whenever AI assistance is used | Accurate, reviewed AI Usage Log |

## 4. Measurement and integrity limitations

- The current generated records are synthetic log-like records. They must not be described as externally sourced real-world data.
- `process_peak_rss_kb` is a process-lifetime high-water mark across sequential algorithm runs, not isolated per-algorithm peak RSS.
- `total_io_bytes` is the sum of logical input and output CSV file sizes, not physical disk-I/O traffic.
- Raw measurement files must be generated by the program and must not be edited by hand.
- The student must enter actual working hours and review all submitted explanations; no time total is inferred from commit timestamps.
