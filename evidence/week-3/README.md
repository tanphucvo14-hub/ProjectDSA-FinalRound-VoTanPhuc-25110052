# Week 3 Evidence

This directory indexes reproducible evidence for Week 3. Raw measurements are preserved as GitHub Actions artifacts or committed as unmodified local measurement CSVs. Screenshots/logs are included only when actually captured.

## 1. Week 2 benchmark source data

The Week 2 480-trial artifact is available from [GitHub Actions run 50226587513](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513), artifact [week2-full-safe-benchmark](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243). It contains 480 raw rows and 96 summary rows.

## 2. Revised Week 3 15-column workload — hosted CI

- Workflow: [run #126 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109)
- Tested commit: [45ecb1a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/45ecb1ad6857779a358a65a111ccf6ecf4e893db)
- Artifact: [week3-record-workload — 17752648772](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772)
- Schema: exactly 15 columns, including `comparisons` and `moves`.
- Validation: 27/27 raw rows report `validated=true`; the CI artifact's independent checks covered all 27 generated outputs.

These hosted CI measurements are Linux measurements and must not be mixed with local Windows timings.

## 3. Revised local Windows workload — 24 December 2026

The student rebuilt the revised source and ran the 100,000-record workload locally on Windows with five repetitions each for Quick, Merge, and Heap Sort.

- Input: 100,000 generated synthetic records, seed `20261222`, 2,677,824 bytes.
- Raw CSV: 15 measurements and exactly 15 columns; `comparisons` and `moves` are present.
- Program validation: all 15 raw rows report `validated=true`.
- Independent output validation: **15/15 PASS**, documented in the two files below.
- Each output file contains 100,000 rows; duplicate IDs, missing IDs, unknown IDs, and content mismatches are all zero; timestamp order and ID tie-break order both pass.

Committed evidence:
- [Raw metrics](windows/week3-final-15col.raw.csv)
- [Summary metrics](windows/week3-final-15col.summary.csv)
- [Independent validation CSV](windows/output-validation-15runs.csv)
- [Detailed validation report](windows/validation-report-15runs.txt)

Median local Windows results:

| Algorithm | Median sort (ms) | Median total wall (ms) | Process peak RSS (KB) |
|---|---:|---:|---:|
| Quick Sort | 8.4832 | 147.8251 | 11,168 |
| Merge Sort | 8.9573 | 148.9185 | 11,564 |
| Heap Sort | 9.6838 | 151.6151 | 11,564 |

These are environment-specific measurements. Process peak RSS is a process-lifetime high-water mark across sequential runs, not isolated per-algorithm peak memory. Input/output byte counts are logical CSV file sizes, not physical disk-I/O counters. The data is synthetic, not an external real-world or openly licensed dataset.

## 4. Earlier local Windows validation — 9-output run

The earlier three-repetition workload and its 9/9 independent validation remain historical evidence. It is separate from the revised five-repetition 15-output run above. Do not substitute the earlier 9/9 report for the revised 15/15 evidence.

## 5. Evidence integrity

- Preserve raw measurements unchanged.
- Keep hosted Linux and local Windows measurements separate.
- Do not describe synthetic data as externally sourced.
- Do not describe logical file sizes as physical disk-I/O counters.
- Do not describe process-wide high-water RSS as per-algorithm RSS.
- No terminal screenshot is claimed unless an actual screenshot is captured and committed.
