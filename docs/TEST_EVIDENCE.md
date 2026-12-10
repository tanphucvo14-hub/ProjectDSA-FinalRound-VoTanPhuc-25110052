# Test Evidence

## Automated CI evidence

<badge>Verified on GitHub Actions</badge>

A GitHub Actions run completed successfully for the C source tree and the strengthened test suite:

- **Workflow:** C build and tests
- **Run:** [Run #8 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/48553348202)
- **Commit:** `8ba40dc4029c3f523148f8e54d4cb66724e11f56`
- **Build step:** successful
- **Correctness-test step:** successful
- **Bounded benchmark smoke-test step:** successful
- **Environment:** GitHub-hosted Ubuntu runner

This is evidence for the code state at the listed commit. Later documentation-only commits do not change the source under test. The latest workflow run should also be checked from the Actions tab before final submission.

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

The CI smoke benchmark is not the full experiment matrix. Do not treat it as completion of the required 480-trial experiment. Record partial/interrupted runs honestly.
