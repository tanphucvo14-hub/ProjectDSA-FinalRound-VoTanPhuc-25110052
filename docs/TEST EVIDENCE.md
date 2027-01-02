> **Canonical test-evidence index:** this shorter file is retained for compatibility. Use [TEST_EVIDENCE.md](TEST_EVIDENCE.md) for the maintained detailed build, CI, and local Windows evidence. The older Week 1/Week 2 links below are historical snapshots.

# Test and Build Evidence

This page indexes recorded build and correctness-test evidence. It does not replace running the commands from a clean checkout before final submission.

## 1. Local Windows / MSYS2 run — 24 December 2026

The student reported compiling the current C sources with GCC 15.2.0 using:

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c src/record_workload.c -o sorting_lab.exe -lpsapi
```

The supplied terminal output reported **10/10 test groups passed across the six sorting algorithms**. The revised 100,000-record workload then ran with five repetitions each for Quick, Merge, and Heap Sort. Its 15 raw measurement rows reported `validated=true`.

The independent validation of the 15 generated output files is recorded separately:
- [Validation CSV](../evidence/week-3/windows/output-validation-15runs.csv)
- [Detailed validation report](../evidence/week-3/windows/validation-report-15runs.txt)

No terminal screenshot is claimed here. The local test result is recorded from the terminal output supplied during development; rerun it from a clean checkout for final defense readiness.

## 2. Hosted CI

The repository's GitHub Actions workflow builds the project with warnings enabled, runs correctness tests and a bounded benchmark, captures environment metadata, and runs the 100,000-record workload.

- [Week 3 workload CI run #126](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109)
- [Week 3 workload artifact](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/51549969109/artifacts/17752648772)
- [Week 3 evidence index](../evidence/week-3/README.md)

## 3. Final clean-checkout verification

Before submission, run the documented GCC build and `.` sorting_lab.exe `--test` commands on a clean checkout. Record the actual date, compiler version, terminal output, and any failures. Do not backdate this verification or replace actual output with a reconstructed transcript.
