# Week 2 Evidence — Algorithm Integration and Benchmarking

This folder records Week 2 repository changes and verification evidence. Do not mark local Windows checks or the full benchmark as complete until they have actually been run.

## Repository changes

1. [b8cf93a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/b8cf93a9571c23b537d98f4a308fe627572dfc1b) — extend correctness tests to cover all four generated input distributions and strengthen invalid-argument checks for all six algorithms.
2. [52e1660](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/52e1660a5c5e17d161d7f3ffb7e864eb249440d5) — make the benchmark compare each algorithm's output against a separately sorted reference array, checking both sorted order and element preservation.
3. [f865dd3](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/f865dd3125289461cb8a3e6822188321ca94bb85) — include the element-preservation result in benchmark failure diagnostics.

## Safe benchmark implementation commits

- [7c9aef4](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/7c9aef4526e4dca440d9ff30ccd69ce9dcb3ce27) — change the four dataset sizes to 100, 250, 500, and 1,000.
- [1d07493](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/1d074938861c8201da824ee16476f06c1d544f12) — make the full-benchmark entry point use the safe maximum size.
- [9eca4a6](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/9eca4a6c5e696d9b70a67c648dc1395db27403c4) — add the `benchmark-full-safe` Make target.
- [f4754ae](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/f4754ae6d206b0d4bac8743f42a91fcd655e22e7) — add the dedicated workflow and CSV validation.

## What the automated tests now cover

- Six algorithms: Insertion, Selection, Bubble (early exit), Quick, Merge, and Heap.
- Basic cases: empty, one element, sorted, reverse sorted, all equal, mixed, negative/positive, and deterministic random values.
- Four generated input distributions: random, nearly sorted, reverse sorted, and many duplicates.
- Invalid inputs for each algorithm: negative length, NULL with positive length, and NULL with zero length (the last is expected to be accepted as an empty array).
- Benchmark verification against a qsort-generated reference result, not only a monotonic-order check.

## Full safe benchmark protocol

The full benchmark matrix uses the safe input sizes **100, 250, 500, and 1,000**, with **5 repetitions** for each combination of six algorithms and four input distributions:

- Expected raw trial rows: **480**.
- Expected summary groups: **96**.
- Expected raw CSV: `results/full-safe.csv`.
- Expected summary CSV: `results/full-safe.csv.summary.csv`.
- Workflow: [Full safe benchmark (480 trials)](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/workflows/full-safe-benchmark.yml).
- Run: [Workflow run #1](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513).
- Artifact name: `week2-full-safe-benchmark` (90-day retention).

The workflow independently verifies row counts, the six algorithm names, four distributions, four sizes, and the `sorted=true` flag before uploading the CSV files.

### Completed run result

- **Status:** Success — [Workflow run #1](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513).
- **Commit tested:** `f4754ae6d206b0d4bac8743f42a91fcd655e22e7`.
- **Correctness tests:** 10/10 test groups passed across six algorithms.
- **Benchmark:** 480 raw trials and 96 summary groups verified successfully.
- **Random seed:** `1797568923`.
- **Artifact:** [Download week2-full-safe-benchmark](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243). Includes both raw and summary CSV files; retained for 90 days.

The benchmark run completed in the GitHub-hosted Ubuntu environment. CPU timings are environment-specific and should be interpreted as measurements from this runner, not as universal performance guarantees.

## CI and local evidence

- **GitHub Actions:** [Run #45 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50224688823), tested commit [90fc9a0](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/90fc9a06a4ddfc2cc9aca569e6c7d01b85309e3a). Build, correctness tests, bounded benchmark, and artifact upload all succeeded.
- **Smoke benchmark artifact:** open the [Run #45 page](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50224688823) and download `week2-smoke-benchmark`; it contains the raw and summary CSV files. Artifact retention is 30 days.
- **Local Windows build/test:** pending student execution.
- **Bounded smoke benchmark:** pending student execution.
- **Full 480-trial benchmark:** not claimed complete.
- **100,000+ CSV/log workload and resource measurements:** not implemented in this Week 2 scope.

## Suggested local commands (PowerShell)

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c -o sorting_lab.exe
.\sorting_lab.exe --test
New-Item -ItemType Directory -Force results
.\sorting_lab.exe --benchmark results/week2-smoke.csv 5 1000
```

Expected test summary after a successful run: **10/10 test groups passed across 6 algorithms**. This is an expected result, not a recorded result until the command has actually run.
