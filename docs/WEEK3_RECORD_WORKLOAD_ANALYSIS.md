# Week 3 — 100,000-Record CSV Workload Results

**Workflow:** [CI run 51095445720](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095445720)  
**Commit tested:** [ea7344d](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/ea7344d016330245d500f5ef3d2f9d49180b0070)  
**Artifact:** [week3-record-workload, artifact 17562054200](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095445720/artifacts/17562054200)  
**Artifact digest:** `sha256:3d08bb979ade190abe1b19255daa1c8180c778bca6746a10bd50182bf6961e64`  
**Retention expiry:** 22 March 2027  
**Status:** CI build, correctness tests, smoke benchmark, environment capture, and 100,000-record workload all succeeded; local-machine replication remains a follow-up task.

## 1. Workload design

The program generates a deterministic shuffled CSV file with 100,000 log-like records. Each row contains:

- `id`: unique record identifier.
- `timestamp_ms`: `id / 10`, so each timestamp has a group of ten records.
- `severity`: `id % 5`.
- `message`: `event_<id>`.

The logical sort key is `(timestamp_ms ASC, id ASC)`. Since timestamp is derived monotonically from ID and ID is the tie-breaker, sorting the integer ID references in ascending order is equivalent to sorting the full records by that composite key.

**Implementation detail:** this is an *indirect record sort*. The full records are stored in an ID-indexed table; the existing integer sorting algorithms reorder an array of record IDs; the program then writes the associated full records in that order. It does not claim that the algorithms move the full record structs themselves. This preserves the existing six-algorithm implementation and exercises CSV parsing, key sorting, validation, and CSV serialization.

The 100,000-record run compares Quick Sort, Merge Sort, and Heap Sort. Insertion, Selection, and Bubble Sort are not run at this scale because their quadratic growth would make the experiment disproportionately expensive; they remain covered by the bounded six-algorithm benchmark.

## 2. Validation and data volume

The successful CI artifact contains:

- One shuffled input CSV with 100,000 records.
- 9 sorted output CSVs: 3 algorithms × 3 repetitions.
- 9 raw measurement rows and 3 summary rows.
- Every raw row reports `validated=true`.

Independent inspection of the artifact confirmed that all nine output files contain exactly 100,000 rows, 100,000 unique IDs, the expected ascending ID order (equivalent to timestamp then ID order), and exactly the same complete record tuples as the input dataset. Each input/output CSV is 2,577,823 bytes.

Per trial, the reported logical file volume is:

- Read: 2,577,823 bytes.
- Written: 2,577,823 bytes.
- Total logical file bytes: 5,155,646 bytes.

These values are file sizes processed by the program, not operating-system physical disk-I/O counters.

## 3. Measured results

The following values are from the three repetitions on the GitHub-hosted `ubuntu-latest` runner. Times are milliseconds.

| Algorithm | Median read | Median sort | Median write | Median total | Min total | Max total |
|---|---:|---:|---:|---:|---:|---:|
| Quick Sort | 37.701 | 9.771 | 12.786 | 60.965 | 57.732 | 63.446 |
| Merge Sort | 38.926 | 9.588 | 13.028 | 62.805 | 62.199 | 64.651 |
| Heap Sort | 36.753 | 11.371 | 12.972 | 62.432 | 58.837 | 63.143 |

The sort-phase medians are close for Quick and Merge Sort in this run (9.771 ms versus 9.588 ms); Heap Sort's median sort phase is 11.371 ms. These are measurements from one CI environment and one generated dataset; three repetitions are preliminary evidence, not enough to claim a universal winner.

The total-time ranking should not be interpreted as a pure algorithm ranking. Quick Sort's median read phase was about 1.2 ms lower than Merge Sort and 0.9 ms higher than Heap Sort, while its sort phase was close to Merge Sort. File reading, parsing, memory allocation, validation, and writing materially contribute to end-to-end time.

## 4. Wall-clock, memory, and I/O measurement definitions

- Wall-clock timing uses `CLOCK_MONOTONIC` on Linux and Query Performance Counter on Windows.
- `read_wall_ms`, `sort_wall_ms`, and `write_wall_ms` are separately timed phases.
- `total_wall_ms` includes per-trial allocation, reading/parsing, sorting, validation, and output writing. It excludes initial input generation and final summary-file writing.
- `input_bytes` and `output_bytes` are CSV file sizes; `total_io_bytes` is their sum. They are logical bytes processed, not physical disk traffic.
- `process_peak_rss_kb` is the process high-water resident set size (Linux `ru_maxrss`; Windows peak working set). The current implementation runs the three algorithms sequentially in one process, so this is a process-lifetime high-water mark and **must not be compared as an isolated per-algorithm memory measurement**. A separate `algorithm_aux_heap_bytes` field now reports the algorithm-owned heap buffer: Merge Sort allocates `record_count * sizeof(int)` bytes for its temporary array; Quick Sort and Heap Sort allocate no auxiliary heap buffer in these implementations. This excludes recursion stack, shared workload arrays, allocator metadata, and runtime/library overhead; it is not a substitute for isolated process peak RSS. The maximum observed process high-water value in the latest run was 10,140 KB (about 9.9 MiB).

Environment captured on 22 December 2026 at 15:26:07 UTC:

- Runner OS: Linux, Ubuntu-based GitHub-hosted `ubuntu-latest`, x86_64.
- Kernel: `7.0.0-1024-azure`.
- CPU: Intel Xeon Platinum 8573C, 4 virtual CPUs.
- Available memory reported by the runner: 15 GiB total; 14 GiB available at capture time.
- Compiler: GCC 15.2.0.
- Build flags from the Makefile: `-std=c11 -O2 -Wall -Wextra -Wpedantic`.
- Random seed: `20261222`.

The run is hosted CI evidence, not a measurement from the student's own computer. The artifact includes `environment.txt` with the full runner snapshot.

## 5. Limitations and next steps

1. Repeat the three-seed workload on the student's local Windows/MinGW environment and preserve the terminal output.
2. Repeat the environment capture on the student's local Windows/MinGW machine and report its compiler version, CPU, RAM, OS, and build flags separately.
3. For actual per-algorithm peak RSS, isolate each algorithm in its own process. The new auxiliary-heap byte field is an exact source-level allocation measure, but does not measure stack or total resident memory. Do not present cumulative process high-water RSS as per-algorithm memory.
4. If the assignment requires actual physical I/O counters, add platform-specific counters; the current byte totals represent logical CSV file sizes.
5. The workload runner now accepts an explicit seed, and CI is configured to run three independent deterministic seeds (20261222, 20261223, 20261224), with all three algorithms matched on the same generated input within each seed. The latest run's measurements must be appended after CI succeeds.
6. Retain the raw artifact and avoid editing measured CSV output manually.

## 6. Reproduction

From the repository root:

```bash
make clean all
make test
make record-workload
```

The target runs 100,000 records and three repetitions for Quick, Merge, and Heap Sort. It writes the input CSV, raw metrics, summary metrics, and sorted output files under `results/`.

The CI workflow performs the same target and uploads the outputs as a 90-day artifact. The student should review the C implementation, be able to explain indirect sorting and the measurement boundaries, and verify the local environment before using these results in the course report.
