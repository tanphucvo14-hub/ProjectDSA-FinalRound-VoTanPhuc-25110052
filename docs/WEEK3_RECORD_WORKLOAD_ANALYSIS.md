# Week 3 — 100,000-Record CSV Workload Results

**Latest workflow:** [CI run 51101826479](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479)  
**Commit tested:** [293c472](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/293c4720aae9401524cc377d7ee57887e1a590a0)  
**Artifact:** [week3-record-workload, artifact 17566630108](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51101826479/artifacts/17566630108)  
**Artifact generated:** 22 December 2026, 15:54:06 UTC  
**Status:** Three-seed CI workload completed successfully: 27 measurements (3 algorithms × 3 seeds × 3 repetitions), all validated.

## 1. Workload design

The program generates deterministic shuffled CSV files containing 100,000 synthetic log-like records per seed. Each row contains:

- `id`: unique record identifier.
- `timestamp_ms`: `id / 10`, so each timestamp has a group of ten records.
- `severity`: `id % 5`.
- `message`: `event_<id>`.

The logical sort key is `(timestamp_ms ASC, id ASC)`. Since timestamp is derived monotonically from ID and ID is the tie-breaker, sorting integer ID references in ascending order is equivalent to sorting the full records by this composite key.

**Implementation detail:** this is an *indirect record sort*. The full records are stored in an ID-indexed table; the existing integer sorting algorithms reorder an array of record IDs; the program then writes the associated full records in that order. It does not claim that the algorithms move full record structs themselves.

The 100,000-record run compares Quick Sort, Merge Sort, and Heap Sort. Insertion, Selection, and Bubble Sort are not run at this scale because their quadratic growth would make the experiment disproportionately expensive; they remain covered by the bounded six-algorithm benchmark.

**Dataset qualification:** these are programmatically generated synthetic records, not a downloaded real-world dataset and not a third-party openly licensed dataset. The experiment demonstrates CSV parsing, indirect key sorting, validation, serialization, and resource measurement. If the official rubric strictly requires a real or openly licensed dataset, that part remains incomplete and must be addressed with a documented dataset source and license; do not describe this synthetic workload as real-world data.

## 2. Validation and data volume

The latest CI artifact contains:

- Three deterministic shuffled input CSV files (seeds `20261222`, `20261223`, and `20261224`), each with 100,000 records.
- 27 sorted output CSVs: 3 algorithms × 3 seeds × 3 repetitions.
- Three per-seed raw measurement files (9 rows each) and three per-seed summary files.
- Every raw measurement row reports `validated=true`.

Independent inspection of all 27 output files confirmed that each contains exactly 100,000 rows, 100,000 unique IDs, the expected ascending ID order (equivalent to timestamp then ID order), and the same complete record tuples as its corresponding input dataset. Each input/output CSV is 2,577,823 bytes.

Per trial, reported logical file volume is:

- Read: 2,577,823 bytes.
- Written: 2,577,823 bytes.
- Total logical file bytes: 5,155,646 bytes.

These are file sizes processed by the program, not operating-system physical disk-I/O counters.

## 3. Three-seed measured results

The table below pools all nine repetitions per algorithm across the three seeds. Times are medians in milliseconds, calculated from the 9 raw rows per algorithm rather than by averaging per-seed medians.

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

Quick Sort has the lowest pooled median sort-phase time in this run (6.778 ms), followed by Merge Sort (7.369 ms) and Heap Sort (8.202 ms). The pooled median total times are close: 35.353 ms for Quick, 35.820 ms for Heap, and 36.675 ms for Merge. The per-seed total-time ordering changes, so these results do not establish a universal winner. The observed differences are preliminary and specific to this generated workload and CI environment.

Total-time ranking is not a pure algorithm ranking. File reading, parsing, memory allocation, validation, and writing materially contribute to end-to-end time. The sort-phase median is the more direct comparison of the sorting stage, but it still reflects this implementation and runner.

## 4. Wall-clock, memory, and I/O measurement definitions

- Wall-clock timing uses `CLOCK_MONOTONIC` on Linux and Query Performance Counter on Windows.
- `read_wall_ms`, `sort_wall_ms`, and `write_wall_ms` are separately timed phases.
- `total_wall_ms` includes per-trial allocation, reading/parsing, sorting, validation, and output writing. It excludes initial input generation and final summary-file writing.
- `input_bytes` and `output_bytes` are CSV file sizes; `total_io_bytes` is their sum. They are logical bytes processed, not physical disk traffic.
- `process_peak_rss_kb` is the process high-water resident set size (Linux `ru_maxrss`; Windows peak working set). The three algorithms run sequentially in one process, so this is a process-lifetime high-water mark and **must not be compared as an isolated per-algorithm memory measurement**.
- `algorithm_aux_heap_bytes` reports the algorithm-owned heap buffer: Merge Sort allocates 400,000 bytes for its temporary integer array at 100,000 records; Quick Sort and Heap Sort allocate no auxiliary heap buffer in these implementations. This excludes recursion stack, shared workload arrays, allocator metadata, and runtime/library overhead; it is not total memory use.

The maximum process high-water RSS observed across the latest artifact was 10,148 KB (about 9.9 MiB). This process-wide value cannot be attributed to one algorithm.

Environment captured in the artifact on 22 December 2026 at 15:54:03 UTC:

- Runner: GitHub-hosted Linux `ubuntu-latest`, x86_64; kernel `7.0.0-1024-azure`.
- CPU: AMD EPYC 9V45, 4 virtual CPUs.
- Memory: 15 GiB total; 14 GiB available at capture time.
- Compiler: GCC 15.2.0.
- Build flags: `-std=c11 -O2 -Wall -Wextra -Wpedantic`.

This is hosted-CI evidence, not a measurement from the student's own computer. The artifact contains `environment.txt` with the runner snapshot.

## 5. Limitations and next steps

1. Reproduce the three-seed workload on the student's local Windows/MinGW environment and preserve terminal output and environment details.
2. For actual per-algorithm peak RSS, isolate each algorithm in its own process or use a documented per-run measurement method. Do not present cumulative process high-water RSS as per-algorithm memory.
3. If the official rubric requires physical I/O counters, add platform-specific counters; current byte totals represent logical CSV file sizes.
4. Confirm whether the rubric accepts a synthetic log-like workload. If it explicitly requires a real or openly licensed dataset, add one with documented provenance and license before claiming R5 is fully satisfied.
5. The selected Musser paper's empirical comparison remains contextual; this project does not implement Introsort or replicate the paper's historical experiment.
6. Retain raw artifact files unchanged and base future claims on reproducible runs.

## 6. Reproduction

From the repository root:

```bash
make clean all
make test
make record-workload
```

The CI workflow runs 100,000 records for Quick, Merge, and Heap Sort with three deterministic seeds and three repetitions per algorithm/seed. It uploads raw metrics, summaries, generated input/output CSVs, and environment details as an artifact.

The student should review the C implementation, explain indirect sorting and measurement boundaries, and verify the local environment before using these results in the course report.
