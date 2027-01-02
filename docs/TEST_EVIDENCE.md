# Test Evidence

## Automated CI evidence

- **Workflow:** C build and tests
- **Run:** [Run #30 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48724672317)
- **Tested commit:** [2543ed317a48355058453f13e4ba5acf05ac4d85](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/2543ed317a48355058453f13e4ba5acf05ac4d85)
- **Job:** `build-and-test`
- **Environment:** GitHub-hosted Ubuntu runner
- **Overall result:** success

The following workflow steps all completed successfully:

1. Check out repository.
2. Build with warnings enabled (`make clean all`).
3. Run correctness tests (`make test`).
4. Run bounded benchmark smoke test (`make benchmark-smoke`).

The run is independently accessible from the GitHub Actions link above. A concise evidence index, including the seven commit links cited in the Week 1 report, is stored in [evidence/week-1/README.md](../evidence/week-1/README.md).

**Scope limitation:** this CI run verifies compilation, the automated correctness-test command, and a bounded smoke benchmark. It does not prove that the complete 480-trial benchmark, the 100,000-record real-world workload, peak-memory measurement, or local Windows verification has been completed.

## Latest Week 3 15-column workload CI verification

- **Workflow run:** [Run #126 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109)
- **Tested commit:** [45ecb1a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/45ecb1ad6857779a358a65a111ccf6ecf4e893db)
- **Artifact:** [week3-record-workload — 17752648772](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772)
- **Build/tests:** build with warnings, correctness tests, and bounded smoke benchmark passed; the 100,000-record workload and artifact upload succeeded.
- **Raw CSV:** three seeds, three algorithms, three repetitions per seed; 27 rows total, exactly 15 fields per row, including `comparisons` and `moves`.
- **Output validation:** 27/27 outputs independently checked for 100,000 rows, unique IDs, ascending IDs, and exact record preservation.

The committed raw files are in [evidence/week-3/ci/](../evidence/week-3/ci/). This is hosted Linux evidence. The revised local Windows run was completed on 24 December 2026 and independently validated on 30 December 2026; see the section below and the committed 15-output validation evidence.

## Local Windows / MSYS2 verification — 24 December 2026

The student supplied terminal output showing a local GCC 15.2.0 build and **10/10 test groups passed across six algorithms**. The revised source was compiled with:

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c src/record_workload.c -o sorting_lab.exe -lpsapi
.\sorting_lab.exe --test
```

The same revised build ran the 100,000-record workload with five repetitions each for Quick, Merge, and Heap Sort. The raw CSV contains 15 rows and 15 columns. Independent validation was completed on 30 December 2026:

- 15 output CSVs checked; each contained 100,000 rows.
- Zero duplicate IDs, missing IDs, unknown IDs, and content mismatches.
- Timestamp ascending and ID tie-break ordering passed for all files.
- Overall result: **15/15 PASS**.

Evidence:
- [15-column raw CSV](../evidence/week-3/windows/week3-final-15col.raw.csv)
- [15-column summary CSV](../evidence/week-3/windows/week3-final-15col.summary.csv)
- [Independent validation CSV](../evidence/week-3/windows/output-validation-15runs.csv)
- [Detailed validation report](../evidence/week-3/windows/validation-report-15runs.txt)

No terminal screenshot is claimed. The local run is documented from the student's supplied terminal text. A fresh clean-checkout local run is still recommended before the 4 January defense; do not represent the historical 24 December run as a new run on 2 January.

## Test coverage implemented

The current test runner exercises all six algorithms against:

- Empty input
- One element
- Already sorted values
- Reverse-sorted values
- All-equal values
- Mixed values
- Negative and positive values
- A deterministic 256-element pseudo-random array with duplicates
- Invalid negative-length argument handling

The test runner compares the complete sorted output with a reference insertion-sort result and checks sorted order.


## Week 2 CI verification

- **Workflow run:** [Run #41 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50224610306)
- **Verified commit:** [222c029](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/222c029d7e47cb93982c37a165145dd9706ce136)
- **Environment:** GitHub-hosted Ubuntu 26.04 runner
- **Build:** `make clean all` completed successfully with the configured warning flags.
- **Correctness tests:** `make test` completed successfully; log reports **10/10 test groups passed across 6 algorithms**.
- **Bounded benchmark:** `make benchmark-smoke` completed successfully and generated `results/smoke.csv` and `results/smoke.csv.summary.csv`.

This is a successful CI verification of the expanded unit tests and bounded benchmark. The smoke benchmark is limited to input sizes up to 1,000; it is not the full 480-trial matrix, a local Windows test, or the real-world 100,000-record workload.

## Latest Week 2 CI run and retained CSV artifact

- **Workflow run:** [Run #45 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50224688823)
- **Tested commit:** [90fc9a0](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/90fc9a06a4ddfc2cc9aca569e6c7d01b85309e3a)
- **Result:** build, 10/10 correctness test groups across six algorithms, bounded benchmark smoke test, and artifact upload all succeeded.
- **CSV artifact:** download `week2-smoke-benchmark` from the workflow run page. It contains `results/smoke.csv` and `results/smoke.csv.summary.csv`; GitHub retains it for 30 days.

This artifact is from the bounded CI smoke benchmark only, not the full 480-trial experiment.

## Week 2 test improvements

The Week 2 test runner was extended in the following commits:

- [b8cf93a](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/b8cf93a9571c23b537d98f4a308fe627572dfc1b): adds generated random, nearly-sorted, reverse-sorted, and duplicate-heavy cases for all six algorithms; checks negative lengths, NULL with positive length, and NULL with zero length.
- [52e1660](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/52e1660a5c5e17d161d7f3ffb7e864eb249440d5): adds an independent `qsort` reference copy to the benchmark and verifies exact element preservation as well as sorted order.
- [f865dd3](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/f865dd3125289461cb8a3e6822188321ca94bb85): improves benchmark failure diagnostics to report whether the output preserved the input elements.

The expanded unit-test runner reported 10/10 test groups across six algorithms in the recorded Week 2 CI run and the supplied local Windows run. The latest repository CI result is tracked separately below; an expected count is not itself a test result.

See [Week 2 Evidence](../evidence/week-2/README.md) for the change list and commands.

## Full benchmark evidence

For the complete matrix with five repetitions:

- Expected raw data rows: 480 (plus header).
- Expected summary rows: 96 (plus header).
- Raw file: `results/benchmark.csv`.
- Summary file: `results/benchmark.csv.summary.csv`.

The CI smoke benchmark is not the full experiment matrix. Do not treat it as completion of the required 480-trial experiment. Record partial or interrupted runs honestly.


## Latest main-branch CI verification — 2 January 2027

The documentation updates on the current `main` branch triggered GitHub Actions [run #168](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/53226885745), which completed successfully on commit `e8f5a0f`. This run executes the current build, correctness tests, bounded benchmark smoke test, and hosted 100,000-record workload. It verifies the hosted Ubuntu environment, not the student's local Windows environment.


The subsequent documentation-only audit changes also passed [GitHub Actions run #187](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/53227313661). The workflow includes the build, correctness tests, smoke benchmark, and hosted 100,000-record workload. It does not replace the student's fresh local clean-checkout verification.
