# Week 3 Progress Report

**Project:** Sorting Algorithm Laboratory — Final Round  
**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Reporting period:** Week 3  
**Actual working time:** [enter an accurate total based on your own records; do not infer it from GitHub timestamps]

## 1. Work completed

Week 3 focused on analyzing the Week 2 benchmark data and extending the project with a reproducible CSV/log-like record workload.

### 1.1 Week 2 benchmark analysis

- Retrieved and inspected the preserved 480-trial GitHub Actions artifact.
- Verified 480 raw trial rows, 96 summary groups, six algorithms, four input distributions, four input sizes, and five repetitions per experiment cell.
- Confirmed that all recorded trials reported sorted output.
- Compared median CPU time, comparisons, and moves across input distributions.
- Identified a Quick Sort versus Merge Sort ranking reversal at n=1,000: Quick Sort was faster on random and duplicate-heavy inputs, while Merge Sort was faster on nearly-sorted and reverse-sorted inputs.
- Documented limitations of the benchmark environment and CPU-time measurements.

Detailed analysis: [WEEK3_BENCHMARK_ANALYSIS.md](WEEK3_BENCHMARK_ANALYSIS.md).

### 1.2 100,000-record CSV workload

- Added `src/record_workload.c` and `src/record_workload.h`.
- Added the `--record-workload` command to `src/main.c`.
- Added a reproducible Make target and GitHub Actions integration.
- Generated deterministic shuffled CSV datasets containing 100,000 synthetic log-like records.
- Implemented indirect record sorting using Quick Sort, Merge Sort, and Heap Sort. The sort key is `(timestamp_ms ASC, id ASC)`; the algorithms reorder record IDs and the program writes the corresponding full records in sorted order.
- Added record-preservation and sorted-order validation.
- Measured read, sort, write, and total wall-clock phases; process peak RSS; and logical input/output file bytes.
- Configured three seeds and three repetitions per algorithm per seed in hosted CI.

The 100,000-record workload intentionally runs Quick, Merge, and Heap Sort. The quadratic Insertion, Selection, and Bubble Sort algorithms remain covered by the bounded six-algorithm benchmark and are not run at this scale.

**Dataset limitation:** the records are generated synthetically by the program. This is a reproducible CSV/log-like workload, not an externally sourced real-world or openly licensed dataset. If the official requirement insists on real/openly licensed data, that criterion still needs a compliant dataset and provenance record.

### 1.3 Verified three-seed hosted-CI results

GitHub Actions [run 51101826479](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479) completed successfully and uploaded [artifact 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108).

The artifact contains 27 raw measurements (3 algorithms × 3 seeds × 3 repetitions). All 27 report `validated=true`. Independent inspection confirmed that all 27 output CSVs preserve all 100,000 records and sort them by the expected key.

Pooled medians across the nine trials per algorithm:

| Algorithm | Median sort time (ms) | Median total time (ms) |
|---|---:|---:|
| Quick Sort | 6.778 | 35.353 |
| Merge Sort | 7.369 | 36.675 |
| Heap Sort | 8.202 | 35.820 |

Quick Sort had the lowest pooled median sort-phase time in this CI run. The per-seed total-time ordering changed, so these measurements do not establish a universal winner. Detailed pooled and per-seed results are in [WEEK3_RECORD_WORKLOAD_ANALYSIS.md](WEEK3_RECORD_WORKLOAD_ANALYSIS.md).

The maximum process high-water RSS was 10,148 KB. This is a process-lifetime peak across sequential algorithm runs, not an isolated per-algorithm peak-memory measurement. I/O values are logical CSV file sizes, not physical disk-I/O counters.

Runner environment: GitHub-hosted Linux `ubuntu-latest`, AMD EPYC 9V45, 4 vCPUs, 15 GiB RAM, GCC 15.2.0, flags `-std=c11 -O2 -Wall -Wextra -Wpedantic`.

### 1.4 Previous local Windows / MSYS2 verification (pre-15-column source)

The student downloaded and extracted the revised repository ZIP, compiled the project locally with GCC 15.2.0 (MSYS2) and the Windows `-lpsapi` library, then ran the automated test suite.

- Unit tests: **10/10 test groups passed across six sorting algorithms**.
- Workload command: `sorting_lab.exe --record-workload results/log-records-100k.csv results/week3-record-workload 100000 3`.
- Input: 100,000 generated records, seed `20261222`, input size 2,677,824 bytes.
- Repetitions: three each for Quick Sort, Merge Sort, and Heap Sort.
- Program validation: all nine raw measurement rows report `validated=true`.
- Independent PowerShell validation: **9/9 output CSVs passed**. Each file contained 100,000 rows and 100,000 unique IDs; every record's timestamp, severity, and message matched the input record with the same ID; ordering by `timestamp_ms ASC, id ASC` was verified.
- The Windows raw metrics, summary metrics, per-file validation results, and validation report are preserved in [evidence/week-3/windows/](../evidence/week-3/windows/).

Local Windows median results:

| Algorithm | Median sort time (ms) | Median total time (ms) | Process peak RSS (KB) |
|---|---:|---:|---:|
| Quick Sort | 8.6411 | 147.1279 | 11,040 |
| Merge Sort | 8.7409 | 148.2127 | 11,556 |
| Heap Sort | 9.6415 | 152.5881 | 11,560 |

Quick Sort had the lowest median sort and total time in this particular Windows run. The differences are small and specific to this machine, generated workload, and three repetitions; they do not establish a universal ranking. Windows results are reported separately from Linux CI results and must not be pooled with them.

The Windows `process_peak_rss_kb` value is a process-lifetime high-water mark across sequential runs, not isolated per-algorithm memory. The byte counts are logical CSV file sizes, not physical disk-I/O counters. The local terminal output was supplied as text; no screenshot is claimed or included.

### 1.5 Revised 15-column workload CSV and hosted CI verification

The raw workload writer was updated to export the `comparisons` and `moves` counters already returned by `SortStats`. The revised raw CSV has exactly 15 columns. See [commit 45ecb1a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/45ecb1ad6857779a358a65a111ccf6ecf4e893db).

The revised source passed [GitHub Actions run #126](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109). The [CI artifact](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772) contains 27 raw measurements across three seeds, three algorithms, and three repetitions per seed. All 27 rows have 15 fields and report `validated=true`; all 27 generated outputs passed independent checks for 100,000 rows, unique IDs, ascending IDs, and exact record preservation. The raw CSVs are committed in [evidence/week-3/ci/](../evidence/week-3/ci/).

Pooled medians across nine hosted Linux measurements per algorithm:

| Algorithm | Median read (ms) | Median sort (ms) | Median write (ms) | Median total (ms) | Median comparisons | Median moves |
|---|---:|---:|---:|---:|---:|---:|
| Quick Sort | 21.4810 | 7.4069 | 9.8378 | 39.0835 | 2,880,871 | 4,413,873 |
| Merge Sort | 19.9663 | 7.2602 | 9.8609 | 37.7524 | 1,536,231 | 3,337,856 |
| Heap Sort | 19.9252 | 8.6003 | 9.8757 | 38.9297 | 3,019,651 | 4,725,297 |

These are hosted Linux results and must not be mixed with the earlier Windows measurements. The previously committed Windows raw CSVs were produced by the old 14-column source; the new local Windows rerun is recorded below and must replace the old Windows evidence after independent output validation.


### 1.6 Revised local Windows workload (15-column source, 24 December 2026)

The student rebuilt and ran the revised source locally on Windows using the same generated 100,000-record input seed, `20261222`, with five repetitions each for Quick, Merge, and Heap Sort.

- Unit tests: **10/10 test groups passed across six algorithms**.
- Workload: **100,000 records × 5 repetitions × 3 algorithms = 15 measurements**.
- Input file: `results/log-records-100k.csv`, 2,677,824 bytes.
- Raw CSV: `results/week3-final-15col.raw.csv`.
- Summary CSV: `results/week3-final-15col.summary.csv`.
- PowerShell raw-file inspection: **15 columns, 15 measurements, zero invalid rows**, and both `comparisons` and `moves` fields present.
- Generated output files: 15 (five each for Quick, Merge, and Heap Sort), each reported as 2,677,824 bytes.
- Independent validation of all 15 output files was subsequently completed on 30 December 2026; see Section 1.7 and the committed validation CSV/report.

Local Windows summary medians:

| Algorithm | Median total time (ms) |
|---|---:|
| Quick Sort | 147.8251 |
| Merge Sort | 148.9185 |
| Heap Sort | 151.6151 |

These measurements belong to the local Windows environment and must not be pooled with hosted Linux CI results. The raw and summary CSVs are committed in the repository: [15-column raw CSV](../evidence/week-3/windows/week3-final-15col.raw.csv) and [summary CSV](../evidence/week-3/windows/week3-final-15col.summary.csv). The independent per-output validation was subsequently completed and is documented in Section 1.7.


### 1.7 Independent validation of all 15 revised Windows outputs — 30 December 2026

The 15 generated output CSVs from the revised five-repetition Windows workload were independently checked against the 100,000-record input. The committed validation results show:

- 15 output files checked: five each for Quick, Merge, and Heap Sort.
- Every output contained exactly 100,000 rows.
- Duplicate IDs: 0; missing IDs: 0; unknown IDs: 0; content mismatches: 0.
- Timestamp ascending: PASS for all files.
- ID ascending on equal timestamps: PASS for all files.
- Overall result: **15/15 PASS; 0 FAIL**.

Evidence: [output-validation-15runs.csv](../evidence/week-3/windows/output-validation-15runs.csv) and [validation-report-15runs.txt](../evidence/week-3/windows/validation-report-15runs.txt). These checks establish output ordering and record preservation; they do not establish benchmark performance superiority.

## 2. Explanation of the Week 3 commit timeline

I worked on the project locally on my personal laptop on 21, 22, and 23 December 2026. I did not commit and push each completed part consistently. In particular, I worked locally on 21 December but did not create a corresponding GitHub commit that day; I then pushed accumulated changes in concentrated batches on 22–23 December. The GitHub timestamps therefore show when changes were committed and pushed, not the complete timeline of local work.

I acknowledge that this prevented the lecturer from monitoring progress continuously. I also did not respond promptly and clearly to the lecturer's earlier Week 2 feedback, and I did not demonstrate the requested improvement before the Week 3 submission. I should have communicated the situation and corrected my workflow earlier. This was my responsibility. I will not alter timestamps, invent daily activities, or infer working hours from GitHub history. For Week 4, I will use daily deliverables and push meaningful, verified changes as they are completed. The dated plan is in [WEEK4_EXECUTION_PLAN.md](WEEK4_EXECUTION_PLAN.md). The day-by-day plan is recorded in [WEEK4_EXECUTION_PLAN.md](WEEK4_EXECUTION_PLAN.md).

## 3. Commit and workflow evidence

The following commits provide a traceable record of the Week 3 implementation, experiments, and evidence updates. Commit identifiers are formatted as Markdown links.

### Core implementation and hosted experiments

- [81cd67e](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/81cd67e13947ce0341fea20e52595db107b63977) — add evidence-based Week 2 benchmark analysis.
- [1c0287c](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/1c0287caa909216b788246b5e3d2268abe353521) — implement reproducible CSV record workload and resource metrics.
- [4547b2d](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/4547b2d277372abd31caa8f626482ddf0dd7349d) — run and preserve the 100,000-record workload in CI.
- [0392178](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/039217893c2b268d2ff6b576927d517c569305a9) — capture compiler and runner environment.
- [683d774](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/683d774f17e89c18dcff0f78420c39a64bf372ce) — finalize initial workload analysis and record-preservation evidence.
- [293c472](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/293c4720aae9401524cc377d7ee57887e1a590a0) — update the three-seed workload and CI experiment.

### Local Windows verification and evidence

- [214e2e0](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/214e2e02c331c6f12ba6b13b5f183925714ca4d6) — add Windows raw workload measurements.
- [bdd3152](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/bdd3152f534a0f9a5f0ce7542ea47740681143e4) — add Windows summary metrics.
- [073454e](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/073454e530606e8f73cf06e93777bf9152811d8b) — add per-output independent validation results.
- [1e9b11e](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/1e9b11e801762c9857cf5e61b430f0d75e0e7296) — add the Windows validation report.
- [6356909](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/6356909d5b3f450355131305f8a2ff4a733c2136) — document the Windows workload analysis separately from Linux CI.
- [67d831f](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/67d831f752b2814fb0b1a24aa4699c6e7f3346a7) — disclose local Windows verification and evidence documentation.
- [e708651](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/e708651ec1957a6981015ab5e31cb4fcdf9b133e) — mark local Windows Week 3 workload verification complete.

GitHub Actions evidence:
- [Build and test run](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479)
- [100,000-record workload artifact](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108)


## 4. Self-review and remaining limitations

1. The workload currently uses generated synthetic records. Confirm whether this satisfies the official rubric; if a real/openly licensed dataset is mandatory, add one and document its source and license.
2. The record sort is indirect: the algorithms sort record IDs, not complete record structs in-place.
3. Process peak RSS is a cumulative process high-water mark and cannot be used to rank per-algorithm memory use.
4. I/O metrics count logical CSV file bytes, not physical disk operations.
5. The earlier Windows evidence used the old 14-column source and must not be presented as the revised local run. The revised Windows run on 24 December used the 15-column source and produced 15 raw measurements and 15 output files. The committed [15-column raw CSV](../evidence/week-3/windows/week3-final-15col.raw.csv), [summary CSV](../evidence/week-3/windows/week3-final-15col.summary.csv), [15-output validation CSV](../evidence/week-3/windows/output-validation-15runs.csv), and [validation report](../evidence/week-3/windows/validation-report-15runs.txt) document the revised run. All 15 outputs passed independent validation on 30 December.
6. The latest hosted CI workload has three seeds and three repetitions per seed (nine measurements per algorithm when pooled). The new local Windows run should use at least five repetitions per algorithm. These results do not establish universal performance claims.
7. The selected Musser paper is used for context; the current implementation is not Introsort and does not reproduce the paper's experiment.
8. The local Windows evidence is based on terminal text supplied by the student; no screenshot or unobserved hardware details are claimed.

The AI Usage Log discloses assistance with benchmark analysis, workload implementation, CI integration, artifact inspection, and documentation. The student is responsible for reviewing the implementation and being able to explain and defend these design choices.

## 5. Plan for Week 4

1. Confirm the exact dataset requirement in the official rubric; if required, use a real/openly licensed dataset with documented provenance.
2. Improve memory measurement by isolating algorithms or using a documented per-run peak-memory method.
3. Complete the selected research-paper comparison without presenting it as a direct Introsort replication.
4. Finalize empirical analysis, requirement traceability, test evidence, and oral-defense notes.
5. Continue making meaningful commits throughout the week.

## 6. AI usage disclosure

ChatGPT assisted with analysis of the Week 2 benchmark artifact, design and implementation of the Week 3 record workload, CI integration, artifact inspection, calculations, and documentation. The student ran the local Windows build, tests, and revised 100,000-record workload and supplied the resulting terminal output; ChatGPT assisted with organizing the validation procedure and documenting the reported evidence. The independent 15-file validation was completed and the 15/15 PASS evidence was committed on 30 December. ChatGPT assisted with the validation procedure and documentation; the student supplied the terminal results. The student is responsible for reviewing the source code, understanding the experiments, and ensuring submitted explanations reflect their own understanding.


## Individual teach-back — student completion required

Before course submission, the student must explain in their own words:

1. Why the 100,000-record workload sorts integer record IDs indirectly rather than moving complete record structs.
2. What the 15/15 independent validation proves, and what it does not prove about performance.
3. Why process-lifetime peak RSS and logical file-byte counts must not be presented as per-algorithm peak memory or physical disk I/O.
4. One design decision or bug from Week 3 and how it was diagnosed and verified.

These are prompts, not completed student answers. The student must supply the explanation based on personal understanding.
