# Test Evidence

## Evidence status

**Status: Awaiting execution evidence.** Source code and test cases are present, but no PASS result is claimed in this document until the workflow or local command has actually completed.

## Automated checks

The GitHub Actions workflow is `.github/workflows/ci.yml`. It is configured to:

1. Run `make clean all` with GCC warning flags.
2. Run `make test`.
3. Run `make benchmark-smoke` with five repetitions and a maximum input size of 1,000.

After the workflow completes, add:
- GitHub Actions run URL:
- Commit SHA:
- Build result:
- Test result:
- Smoke benchmark result:

## Local Windows verification

Run these commands in PowerShell from the repository root:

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

The test runner compares the complete sorted output with a reference insertion-sort result and checks sorted order. These are implemented test cases, not yet proof of successful execution until a run is recorded.

## Full benchmark evidence

For the complete matrix with five repetitions:
- Expected raw data rows: 480 (plus header).
- Expected summary rows: 96 (plus header).
- Raw file: `results/benchmark.csv`.
- Summary file: `results/benchmark.csv.summary.csv`.

Do not attach partial output as if it were the full matrix. Record any interrupted runs and explain them.
