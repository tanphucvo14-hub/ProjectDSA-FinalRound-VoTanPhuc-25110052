# Week 3 — 100,000-Record CSV Workload: Initial Results

**Workflow:** [CI run 51095010652](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095010652)  
**Commit tested:** [963e150](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/963e1501802f58d4ad8cb16acdfd8b9792b5237e)  
**Artifact:** [week3-record-workload, artifact 17563045375](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51095010652/artifacts/17563045375)  
**Artifact digest:** `sha256:e48e835ab3f0757e7c79a5447d8e6e6dc3ed8b47f4d6364b18857ce19b5134e6`  
**Retention expiry:** 22 March 2027  
**Status:** Initial CI execution succeeded; environment metadata and local-machine replication remain follow-up tasks.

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

Independent inspection of the artifact confirmed that all nine output files contain exactly 100,000 rows, 100,000 unique IDs, and the expected ascending ID order (equivalent to timestamp then ID order). Each input/output CSV is 2,577,823 bytes.

Per trial, the reported logical file volume is:

- Read: 2,577,823 bytes.
- Written: 2,577,823 bytes.
- Total logical file bytes: 5,155,646 bytes.

These values are file sizes processed by the program, not operating-system physical disk-I/O counters.

## 3. Measured results

The following values are from the three repetitions on the GitHub-hosted `ubuntu-latest` runner. Times are milliseconds.

| Algorithm | Median read | Median sort | Median write | Median total | Min total | Max total |
|---|---:|---:|---:|---:|---:|---:|
| Quick Sort | 27.421 | 8.059 | 10.582 | 46.558 | 43.492 | 46.982 |
| Merge Sort | 22.335 | 7.895 | 10.543 | 41.381 | 41.092 | 42.226 |
| Heap Sort | 22.282 | 9.363 | 10.684 | 42.802 | 42.503 | 43.234 |

The sort-phase medians are close for Quick and Merge Sort in this run (8.059 ms versus 7.895 ms). Heap Sort's median sort phase is 9.363 ms. These are measurements from one CI environment and one generated dataset; three repetitions are preliminary evidence, not enough to claim a universal winner.

The total-time ranking should not be interpreted as a pure algorithm ranking. Quick Sort's median read phase was about 5 ms higher than the other two in this run, while its sort-phase time was close to Merge Sort. File reading, parsing, memory allocation, validation, and writing materially contribute to end-to-end time.

## 4. Wall-clock, memory, and I/O measurement definitions

- Wall-clock timing uses `CLOCK_MONOTONIC` on Linux and Query Performance Counter on Windows.
- `read_wall_ms`, `sort_wall_ms`, and `write_wall_ms` are separately timed phases.
- `total_wall_ms` includes per-trial allocation, reading/parsing, sorting, validation, and output writing. It excludes initial input generation and final summary-file writing.
- `input_bytes` and `output_bytes` are CSV file sizes; `total_io_bytes` is their sum. They are logical bytes processed, not physical disk traffic.
- `process_peak_rss_kb` is the process high-water resident set size (Linux `ru_maxrss`; Windows peak working set). The current implementation runs the three algorithms sequentially in one process, so this is a process-lifetime high-water mark and **must not be compared as an isolated per-algorithm memory measurement**. The maximum observed value in the first run was 10,144 KB (about 9.9 MiB).

The first successful run preceded the environment-capture step. A follow-up CI run was configured to preserve the exact compiler, CPU, memory, and runner metadata; update this report with that artifact before final submission.

## 5. Limitations and next steps

1. Repeat on the student's local Windows/MinGW environment and preserve the terminal output.
2. Capture and report exact compiler version, CPU model, available RAM, OS image, and compile flags from the follow-up CI environment artifact.
3. For algorithm-specific peak memory, isolate each algorithm in its own process or use a documented per-run measurement method. Do not present the current cumulative process high-water mark as per-algorithm memory.
4. If the assignment requires actual physical I/O counters, add platform-specific counters; the current byte totals represent logical CSV file sizes.
5. Use additional independent dataset seeds for a stronger statistical comparison while keeping each algorithm matched on the same input.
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
