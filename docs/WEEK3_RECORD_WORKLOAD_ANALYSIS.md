# Week 3 — 100,000-Record CSV Workload Results

**Hosted CI workflow:** [run 51101826479](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479)  
**CI commit tested:** [293c472](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/293c4720aae9401524cc377d7ee57887e1a590a0)  
**CI artifact:** [week3-record-workload, artifact 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108)  
**Local Windows evidence:** [evidence/week-3/windows/](../evidence/week-3/windows/)  
**Status:** Hosted three-seed CI workload and local Windows workload both completed and validated. Their measurements are reported separately.

## 1. Workload design

The program generates deterministic shuffled CSV files containing 100,000 synthetic log-like records per seed. Each row contains:

- `id`: unique record identifier.
- `timestamp_ms`: `id / 10`, so each timestamp has a group of ten records.
- `severity`: `id % 5`.
- `message`: `event_<id>`.

The logical sort key is `(timestamp_ms ASC, id ASC)`. Since timestamp is derived monotonically from ID and ID is the tie-breaker, sorting integer ID references in ascending order is equivalent to sorting the full records by this composite key.

**Implementation detail:** this is an *indirect record sort*. The full records are stored in an ID-indexed table; the existing integer sorting algorithms reorder an array of record IDs; the program then writes the associated full records in that order. It does not claim that the algorithms move full record structs themselves.

The 100,000-record workload compares Quick Sort, Merge Sort, and Heap Sort. Insertion, Selection, and Bubble Sort are not run at this scale because their quadratic growth would make the experiment disproportionately expensive; they remain covered by the bounded six-algorithm benchmark.

**Dataset qualification:** these are programmatically generated synthetic records, not a downloaded real-world dataset and not a third-party openly licensed dataset. The experiment demonstrates CSV parsing, indirect key sorting, validation, serialization, and resource measurement. If the official rubric strictly requires a real or openly licensed dataset, that part remains incomplete and must be addressed with a documented dataset source and license.

## 2. Hosted-CI validation and data volume

The latest CI artifact contains three deterministic shuffled input CSV files (seeds `20261222`, `20261223`, and `20261224`), 27 sorted output CSVs (3 algorithms × 3 seeds × 3 repetitions), 27 raw measurement rows, three per-seed summary files, and an environment snapshot.

All 27 raw measurements report `validated=true`. Independent inspection confirmed that each output contains exactly 100,000 rows, 100,000 unique IDs, the expected ascending ID order (equivalent to timestamp then ID order), and the same complete record tuples as its corresponding input dataset. Each input/output CSV is 2,577,823 bytes.

Per CI trial, reported logical file volume is 2,577,823 bytes read and 2,577,823 bytes written, 5,155,646 bytes total. These are logical CSV file sizes, not physical disk-I/O counters.

## 3. Hosted-CI three-seed measured results

The following table pools all nine repetitions per algorithm across three seeds. Times are medians in milliseconds, calculated from the nine raw rows per algorithm.

| Algorithm | Median read | Median sort | Median write | Median total | Min total | Max total |
|---|---:|---:|---:|---:|---:|---:|
| Quick Sort | 19.576 | 6.778 | 8.698 | 35.353 | 33.351 | 49.068 |
| Merge Sort | 18.387 | 7.369 | 8.794 | 36.675 | 32.916 | 40.570 |
| Heap Sort | 18.553 | 8.202 | 8.828 | 35.820 | 33.720 | 52.598 |

Per-seed median total wall-clock times (ms):

| Seed | Quick Sort | Merge Sort | Heap Sort |
|---|---:|---:|---:|
| 20261222 | 35.303 | 36.675 | 35.656 |
| 20261223 | 35.633 | 38.972 | 34.448 |
| 20261224 | 33.999 | 33.438 | 37.901 |

Quick Sort has the lowest pooled median sort-phase time in this CI run. The per-seed total-time ordering changes, so these results do not establish a universal winner. File reading, parsing, allocation, validation, and writing contribute materially to end-to-end time.

## 4. Local Windows / MSYS2 reproduction

The student ran the project from the extracted repository ZIP on Windows PowerShell.

**Build and tests**

- Compiler: GCC 15.2.0 (Rev13, MSYS2 project).
- Build flags: `-std=c11 -O2 -Wall -Wextra -Wpedantic`, include path `-Isrc`, Windows library `-lpsapi`.
- GNU Make was not available in the PowerShell PATH, so the equivalent GCC compile command was run directly.
- Automated tests: **10/10 test groups passed across six algorithms**.
- No screenshot is included; the observed terminal output was supplied as text.

**Workload command**

```powershell
.\sorting_lab.exe --record-workload results/log-records-100k.csv results/week3-record-workload 100000 3
```

- Input: 100,000 generated records, seed `20261222`, 2,677,824 bytes.
- Repetitions: three each for Quick, Merge, and Heap Sort.
- Program validation: all nine raw rows report `validated=true`.
- Independent PowerShell validation: **9/9 output files passed**. Each had exactly 100,000 rows and 100,000 unique IDs; each record's `timestamp_ms`, `severity`, and `message` matched the input record with the same ID; sort order `timestamp_ms ASC, id ASC` was verified.

The raw and summary measurements and independent validation results are committed under [evidence/week-3/windows/](../evidence/week-3/windows/).

### Local Windows results

| Algorithm | Median read (ms) | Median sort (ms) | Median write (ms) | Median total (ms) | Min total (ms) | Max total (ms) | Process peak RSS (KB) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Quick Sort | 94.6310 | 8.6411 | 43.5511 | 147.1279 | 143.3741 | 150.8308 | 11,040 |
| Merge Sort | 94.8102 | 8.7409 | 44.2065 | 148.2127 | 147.1955 | 148.7403 | 11,556 |
| Heap Sort | 96.0758 | 9.6415 | 44.0431 | 152.5881 | 148.3350 | 153.9031 | 11,560 |

Quick Sort had the lowest median sort and total time in this particular local run. The differences are small and specific to this machine, generated workload, and three repetitions; they do not establish a universal ranking. These Windows measurements must not be pooled with hosted Linux measurements because the operating systems, hardware, runtime, and measurement environments differ.

The maximum process high-water RSS was 11,560 KB. Each summary row reports a process-lifetime high-water mark observed during sequential algorithm runs; it is not an isolated per-algorithm peak-memory measurement. Input and output sizes were each 2,677,824 bytes, giving 5,355,648 logical CSV bytes per trial. These are file sizes, not physical disk traffic.

## 5. Measurement definitions and limitations

- Wall-clock timing uses `CLOCK_MONOTONIC` on Linux and Query Performance Counter on Windows.
- `read_wall_ms`, `sort_wall_ms`, and `write_wall_ms` are separately timed phases.
- `total_wall_ms` includes per-trial allocation, reading/parsing, sorting, validation, and output writing. It excludes initial input generation and final summary-file writing.
- `input_bytes` and `output_bytes` are CSV file sizes; `total_io_bytes` is their sum. They are logical bytes processed, not physical disk traffic.
- `process_peak_rss_kb` is the process high-water resident set size. Since algorithms run sequentially in one process, it cannot be attributed to an individual algorithm.
- The CI artifact's `algorithm_aux_heap_bytes` reports algorithm-owned heap buffers only; it is not total memory use.

**Hosted CI environment:** GitHub-hosted Linux `ubuntu-latest`, AMD EPYC 9V45, 4 vCPUs, 15 GiB RAM, GCC 15.2.0, flags `-std=c11 -O2 -Wall -Wextra -Wpedantic`.

**Local Windows environment:** Windows PowerShell and GCC 15.2.0 from MSYS2. The exact CPU model and Windows build number were not captured in the supplied terminal output, so they are intentionally not asserted here.

## 6. Limitations and next steps

1. Confirm whether the rubric accepts a synthetic log-like workload. If it explicitly requires a real or openly licensed dataset, add one with documented provenance and license.
2. For actual per-algorithm peak RSS, isolate each algorithm in its own process or use a documented per-run measurement method. Do not present cumulative process high-water RSS as per-algorithm memory.
3. If the rubric requires physical I/O counters, add platform-specific counters; current byte totals represent logical CSV file sizes.
4. The selected Musser paper's empirical comparison remains contextual; this project does not implement Introsort or replicate the paper's historical experiment.
5. Retain raw measurements unchanged and base future claims on reproducible runs.

## 7. Hosted-CI reproduction

From the repository root:

```bash
make clean all
make test
make record-workload
```

The CI workflow runs 100,000 records for Quick, Merge, and Heap Sort with three deterministic seeds and three repetitions per algorithm/seed. It uploads raw metrics, summaries, generated input/output CSVs, and environment details as an artifact.
