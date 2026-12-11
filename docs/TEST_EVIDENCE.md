# Test Evidence

## Latest automated CI evidence

- **Workflow:** C build and tests
- **Run:** [Run #26 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48724392960)
- **Tested commit:** [d0e2b17527515ecca671d7f172803bfb1f1ca124](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/commit/d0e2b17527515ecca671d7f172803bfb1f1ca124)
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

## Local Windows verification

The GitHub Actions result does not replace testing on the student's Windows machine. Run these commands in PowerShell from the repository root:

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c -o sorting_lab.exe
.\sorting_lab.exe --test
New-Item -ItemType Directory -Force results
.\sorting_lab.exe --benchmark results/smoke.csv 5 1000
```

Attach a screenshot or copy the complete terminal output below after execution.

### Local build output

_Pending student evidence._

### Local test output

_Pending student evidence._

### Smoke benchmark output

_Pending student evidence._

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

## Full benchmark evidence

For the complete matrix with five repetitions:

- Expected raw data rows: 480 (plus header).
- Expected summary rows: 96 (plus header).
- Raw file: `results/benchmark.csv`.
- Summary file: `results/benchmark.csv.summary.csv`.

The CI smoke benchmark is not the full experiment matrix. Do not treat it as completion of the required 480-trial experiment. Record partial or interrupted runs honestly.
