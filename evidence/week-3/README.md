# Week 3 Evidence

This directory indexes reproducible evidence for Week 3. Raw measurements are preserved as GitHub Actions artifacts or committed as unmodified local measurement CSVs. Screenshots/logs are included only when actually captured.

## 1. Week 2 benchmark source data

The Week 2 480-trial artifact is available from [GitHub Actions run 50226587513](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513), artifact [week2-full-safe-benchmark](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243). It contains 480 raw rows and 96 summary rows.

## 2. Latest Week 3 15-column raw workload — hosted CI

- Workflow: [run #126 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109)
- Tested commit: [45ecb1a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/45ecb1ad6857779a358a65a111ccf6ecf4e893db)
- Artifact: [week3-record-workload — 17752648772](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772)
- Committed raw CSVs: [CI evidence folder](ci/)
- Schema: exactly 15 columns, including `comparisons` and `moves`.
- Validation: 27/27 raw rows report `validated=true`; 27/27 outputs passed independent record-preservation checks.

The CI raw CSVs are hosted Linux measurements. The historical Windows CSVs in the section below are from the previous 14-column version and are retained only as historical evidence. A revised local Windows run was completed on 24 December 2026; see section 4A. Its new raw/summary files and independent validation report still need to be committed after output validation.

## 3. Previous Week 3 three-seed record workload — hosted CI

- Workflow: [run 51101826479](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479)
- Artifact: [week3-record-workload — 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108)
- Tested commit: [293c472](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/293c4720aae9401524cc377d7ee57887e1a590a0)
- Contents: three 100,000-record synthetic CSV inputs; 27 sorted output CSVs; 27 raw measurement rows; three per-seed summary CSVs; environment snapshot.
- Validation: all 27 measurements report `validated=true`; all 27 output files were independently checked for row count, unique IDs, sorted order, and full record preservation.

See [WEEK3_RECORD_WORKLOAD_ANALYSIS.md](../../docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md) for pooled and per-seed medians, environment details, measurement definitions, and limitations.

## 4. Previous local Windows / MSYS2 evidence (14-column source)

The student ran the project locally on Windows PowerShell using GCC 15.2.0 (MSYS2).

- Build: GCC compilation completed successfully with `-std=c11 -O2 -Wall -Wextra -Wpedantic` and `-lpsapi`.
- Unit tests: 10/10 test groups passed across six sorting algorithms.
- Workload: 100,000 synthetic records, seed `20261222`, three repetitions each for Quick, Merge, and Heap Sort.
- Program validation: all nine raw measurement rows report `validated=true`.
- Independent PowerShell validation: all nine output CSVs passed checks for 100,000 rows, unique IDs, exact record-content preservation against the input, and ordering by `timestamp_ms ASC, id ASC`.

Files in [windows/](windows/):
- [Raw metrics](windows/week3-record-workload.raw.csv)
- [Summary metrics](windows/week3-record-workload.summary.csv)
- [Independent output validation](windows/output-validation.csv)
- [Validation report](windows/validation-report.txt)

Local Windows median results:

| Algorithm | Median sort (ms) | Median total (ms) | Process peak RSS (KB) |
|---|---:|---:|---:|
| Quick Sort | 8.6411 | 147.1279 | 11,040 |
| Merge Sort | 8.7409 | 148.2127 | 11,556 |
| Heap Sort | 9.6415 | 152.5881 | 11,560 |

These are local Windows measurements and must be interpreted separately from hosted Linux CI measurements. The Windows process peak RSS is a process-lifetime high-water mark across sequential algorithm runs, not isolated per-algorithm memory. The input and output byte counts are logical CSV file sizes, not physical disk-I/O counters.


## 4A. Revised local Windows run — 24 December 2026 (15-column source)

The student rebuilt the revised source and ran the 100,000-record workload locally on Windows with five repetitions each for Quick, Merge, and Heap Sort.

- Unit tests: 10/10 groups passed across six algorithms.
- Input: 100,000 generated records, seed `20261222`, 2,677,824 bytes.
- Raw measurements: 15 rows and exactly 15 columns; `comparisons` and `moves` are present.
- Program validation: zero raw rows had `validated` other than `true`.
- Output generation: 15 CSV files were created, five per algorithm; each listed output file was 2,677,824 bytes.
- Median total wall time: Quick 147.8251 ms; Merge 148.9185 ms; Heap 151.6151 ms.
- Independent per-file validation: pending. Do not interpret the generated-file count or program validation field as a substitute for independent validation.

The revised local raw and summary CSVs currently exist in the student's local `results/` directory. They have not yet been committed to this evidence folder. Once the 15 outputs pass independent checks, preserve the raw CSV unchanged and add the raw/summary files plus the validation CSV/report here. The terminal output was supplied as text; no screenshot is claimed.

## 5. Related analysis and report

- [Week 2 benchmark analysis](../../docs/WEEK3_BENCHMARK_ANALYSIS.md)
- [100,000-record workload analysis](../../docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md)
- [Week 3 progress report](../../docs/WEEK3_REPORT.md)

## 6. Evidence limitations and integrity

- The CI and local Windows datasets are synthetic and generated by the program; they must not be described as third-party real-world or openly licensed datasets.
- `process_peak_rss_kb` is a process-lifetime high-water mark across sequential runs, not an isolated per-algorithm RSS measurement.
- I/O byte totals are logical CSV file sizes, not physical disk-I/O counters.
- Keep raw measurements separate from interpretation and do not edit raw CSV output by hand.
- Record the exact command, seed, environment, and date for every new run.
- No terminal screenshot is included because only terminal text output was provided; add screenshots only if actually captured.
