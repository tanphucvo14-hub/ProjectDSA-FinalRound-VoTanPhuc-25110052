# Sorting Algorithm Laboratory — Final Round

**Student:** Vo Tan Phuc  
**Student ID:** 25110052  
**Course:** Data Structures and Algorithms  
**Stage:** Final Round — continuation of the First-Round laboratory

## 1. Project overview

This project evaluates six comparison-based sorting algorithms and explains their correctness, theoretical complexity, measured operation counts, runtime behavior, and limitations. It continues the First-Round project rather than treating the Final Round as an unrelated implementation.

First-Round reference: [DSA-Sorting-Algorithm-Laboratory](https://github.com/Lethanhvinh2007/DSA-Sorting-Algorithm-Laboratory).

Algorithms in this repository:
1. Insertion Sort
2. Selection Sort
3. Bubble Sort with early exit
4. Quick Sort (median-of-three pivot, three-way partition)
5. Merge Sort
6. Heap Sort

Quick Sort's current implementation is a documented change from the earlier two-way Lomuto baseline. Do not describe it as an identical carry-over.

## 2. Requirements and deliverables

The project README's Final-Round requirements are mapped in [Requirement Traceability Matrix](docs/REQUIREMENT%20TRACEABILITY.md).

| Requirement | Current status |
|---|---|
| Six algorithms and correctness tests | Implemented; latest CI build and correctness-test job passed |
| Four input types × four sizes | Safe matrix completed: 96 summary groups and 480 raw trials in Week 2 |
| At least five trials; median/min/max | Five repetitions per cell; raw and summary CSV artifact preserved |
| Peer-reviewed paper and empirical-claim check | Paper selected; contextual Heap/Quick timing ratios calculated from the Week 2 artifact; student must review the interpretation and source passage |
| 100,000+ CSV/log record workload; wall-clock, peak memory, I/O | Revised 15-column raw CSV exports timings, process peak RSS, logical I/O, comparisons, and moves; hosted CI run #126 passed. Local Windows rerun on revised source completed on 2026-12-24 with 15 measurements and five repetitions per algorithm; revised raw and summary CSVs are committed. Independent validation completed: 15/15 output files passed; dataset is synthetic and RSS is process-wide |
| Complexity and Knuth comparison | Theoretical bounds and measured Week 2/Week 3 comparisons documented; exact Knuth page and operation-count definition still require student verification |
| Ranking reversal analysis | Initial Quick-vs-Merge reversal identified at n=1,000; see Week 3 benchmark analysis |

Required written deliverables:
- Problem restatement, design and First-Round continuation summary: [Self-Explanation](docs/SELF%20EXPLANATION.md) and [System Design](docs/SYSTEM_DESIGN.md).
- Self-Explanation for every requirement: [docs/SELF%20EXPLANATION.md](docs/SELF%20EXPLANATION.md).
- Complexity analysis and Knuth discussion: [docs/COMPLEXITY%20ANALYSIS.md](docs/COMPLEXITY%20ANALYSIS.md).
- Final empirical analysis template: [docs/FINAL%20ANALYSIS.md](docs/FINAL%20ANALYSIS.md).
- Test evidence (canonical detailed index): [docs/TEST_EVIDENCE.md](docs/TEST_EVIDENCE.md).
- Week 1 evidence index: [evidence/week-1/README.md](evidence/week-1/README.md).
- Week 2 progress report template: [docs/WEEK2_REPORT.md](docs/WEEK2_REPORT.md) (complete the required student information, actual working hours, narrative of completed work, and next-week plan before course submission).
- Week 2 verification evidence: [evidence/week-2/README.md](evidence/week-2/README.md).
- Week 3 execution plan: [docs/WEEK3_EXECUTION_PLAN.md](docs/WEEK3_EXECUTION_PLAN.md).
- Week 3 progress report draft: [docs/WEEK3_REPORT.md](docs/WEEK3_REPORT.md).
- Week 4 catch-up/status report: [docs/WEEK4_REPORT.md](docs/WEEK4_REPORT.md).
- Week 3 resubmission explanation: [docs/WEEK3_RESUBMISSION.md](docs/WEEK3_RESUBMISSION.md).
- Day-by-day Week 4 plan: [docs/WEEK4_EXECUTION_PLAN.md](docs/WEEK4_EXECUTION_PLAN.md).
- Latest 15-column raw CSVs: [evidence/week-3/ci/](evidence/week-3/ci/).
- Week 3 initial benchmark analysis: [docs/WEEK3_BENCHMARK_ANALYSIS.md](docs/WEEK3_BENCHMARK_ANALYSIS.md).
- Week 3 evidence index: [evidence/week-3/README.md](evidence/week-3/README.md).
- Week 3 100,000-record workload analysis: [docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md](docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md).
- Research reference and verification protocol: [research/Selected%20Paper.md](research/Selected%20Paper.md).
- AI Usage Log: [docs/AI%20USAGE_LOG.md](docs/AI%20USAGE_LOG.md).
- Oral/live defense preparation: [docs/ORAL%20DEFENSE.md](docs/ORAL%20DEFENSE.md) and [10-question defense self-quiz](docs/DEFENSE_QA.md).
- Rubric readiness audit: [docs/RUBRIC_READINESS_AUDIT.md](docs/RUBRIC_READINESS_AUDIT.md).

**Important:** source code being present does not prove that tests passed. No benchmark result, test PASS, workload metric, or research conclusion should be reported until it has been produced and checked. The course assessment rubric was supplied separately on 2 January 2027. See [Rubric Readiness Audit](docs/RUBRIC_READINESS_AUDIT.md) and the updated [Requirement Traceability Matrix](docs/REQUIREMENT%20TRACEABILITY.md).

## 3. Build and run

### Windows PowerShell (GCC / MinGW)

From the repository root:

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c src/record_workload.c -lpsapi -o sorting_lab.exe

.\sorting_lab.exe --help
.\sorting_lab.exe --test

New-Item -ItemType Directory -Force results
.\sorting_lab.exe --benchmark results/smoke.csv 5 1000
```

The bounded smoke benchmark uses all four input types and all six algorithms, but limits n to 1,000. It creates:
- `results/smoke.csv`: raw trial records.
- `results/smoke.csv.summary.csv`: median, minimum, and maximum CPU time by experiment cell.

Run the complete six-algorithm safe matrix:

```powershell
.\sorting_lab.exe --benchmark results\benchmark.csv 5 1000
```

The six-algorithm matrix is deliberately capped at n=1,000 because Insertion, Selection, and Bubble Sort have quadratic behavior. The separate 100,000-record CSV workload compares Quick Sort, Merge Sort, and Heap Sort:

```powershell
.\sorting_lab.exe --record-workload results\log-records-100k.csv results\week3-record-workload 100000 3
```

### Linux / macOS with Make

```bash
make
make test
make benchmark-smoke
make benchmark
make record-workload
```

## 4. Benchmark design

The full experiment matrix is:
- 6 algorithms
- 4 input distributions: random, nearly sorted, reverse sorted, many duplicates
- 4 safe sizes: 100, 250, 500, 1,000
- 5 repetitions per cell

Expected full data volume: 96 experiment cells × 5 repetitions = 480 raw trial rows (plus CSV header), and 96 summary rows (plus header).

The six-algorithm benchmark records comparisons, moves, CPU time in milliseconds, seed, and sortedness validation. It writes raw and summary CSV files separately. The separate Week 3 record workload handles 100,000 CSV records with Quick, Merge, and Heap Sort, using monotonic wall-clock phase timing, process peak RSS, logical file-byte counts, and record-preservation checks.

### Measurement definitions and limits

- `comparisons`: key comparisons performed by the algorithm, including Quick Sort's median-of-three pivot comparisons.
- `moves`: writes to array elements; a swap counts as three writes. This is a project-specific convention, not a hardware instruction count.
- `cpu_time_ms`: C `clock()` process CPU time. It is **not** wall-clock time.
- The benchmark reuses the same generated base input within each experiment cell and copies it before each trial to keep algorithm inputs equivalent.
- The integer-array benchmark does not measure peak memory or a real CSV/log workload; those are handled by the separate `--record-workload` experiment. The current process peak RSS is a process-lifetime high-water mark, not an isolated per-algorithm peak.

## 5. Repository structure

```text
src/
  main.c
  sorting_algorithms.c/.h
  data_generator.c/.h
  test_cases.c/.h
  benchmark.c/.h
  record_workload.c/.h
docs/
  REQUIREMENT TRACEABILITY.md
  SELF EXPLANATION.md
  COMPLEXITY ANALYSIS.md
  TEST_EVIDENCE.md
  AI USAGE_LOG.md
  ORAL DEFENSE.md
  SYSTEM_DESIGN.md
  WEEK1_PLAN.md
  WEEK1_REPORT.md
  WEEK2_REPORT.md
  WEEK3_EXECUTION_PLAN.md
  WEEK3_BENCHMARK_ANALYSIS.md
  WEEK3_RECORD_WORKLOAD_ANALYSIS.md
  IMPLEMENTATION NOTES.md
evidence/
  week-1/
  week-2/
    README.md
  week-3/
    README.md
research/
  Selected Paper.md
.github/workflows/
  ci.yml
Makefile
README.md
```

## 6. Automated checks

GitHub Actions is configured to build with warnings enabled, run correctness tests, run a bounded smoke benchmark, capture runner/compiler environment metadata, and execute the 100,000-record CSV workload on pushes and pull requests. The latest verified CI run at the 2 January 2027 repository audit is [run #191 — successful](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/53227391056), which passed the build, correctness tests, bounded benchmark, environment capture, and 100,000-record workload. See [Week 3 evidence](evidence/week-3/README.md) and the [Week 3 workload analysis](docs/WEEK3_RECORD_WORKLOAD_ANALYSIS.md).

This CI result is not a substitute for local Windows verification or the full benchmark matrix.

## 7. Academic integrity and final submission

The [AI Usage Log](docs/AI%20USAGE_LOG.md) records the AI-assisted planning, coding, debugging, and writing performed during development. The student must review the log, understand the code, and comply with the instructor's Academic Integrity & AI Usage Policy.

Before submission:
1. Reconcile every row in [Requirement Traceability Matrix](docs/REQUIREMENT%20TRACEABILITY.md) against the official assignment and rubric.
2. Run and save actual test evidence.
3. Run the required experiments and preserve raw data.
4. Preserve the revised local Windows 15-column 100,000-record workload (completed 2026-12-24 with five repetitions per algorithm); its raw CSV, summary, and independent 15/15 validation evidence are committed under `evidence/week-3/windows/`. Keep process-wide RSS and logical file-byte limitations explicit.
5. Review the selected research claim and contextual comparison; the n=1,000 Quick/Merge ranking reversal is already documented in the Week 2 benchmark analysis.
6. Complete the report and prepare for the oral/live defense.

Do not fabricate evidence or claim unfinished work is complete.
