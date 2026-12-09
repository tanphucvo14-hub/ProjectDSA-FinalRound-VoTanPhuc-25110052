# System Design — Sorting Algorithm Laboratory Final Round

**Student:** Vo Tan Phuc — 25110052  
**Status:** Preliminary design based on inspection of First-Round README and source files. Revise after implementation decisions are confirmed.

## 1. Design goals

The Final-Round system extends the inherited C laboratory while preserving its useful structure. It must:
1. Execute six comparison-based sorting algorithms.
2. Give all algorithms equivalent copies of the same generated input.
3. Validate correctness before accepting measurements.
4. Record comparable operation counters with explicit definitions.
5. Collect at least five timing trials per experiment cell and summarize median, minimum, and maximum.
6. Export raw experimental records to CSV.
7. Support a realistic CSV/log workload and report wall-clock time, peak memory, and I/O.
8. Keep experiment settings and environment details reproducible.

## 2. High-level logical architecture

```text
                    +-------------------------+
                    |       main.c / CLI      |
                    | menu and command routing|
                    +------------+------------+
                                 |
              +------------------+------------------+
              |                  |                  |
              v                  v                  v
      +---------------+  +---------------+  +------------------+
      | Test Runner   |  | Benchmark     |  | Real Workload    |
      | hand-trace    |  | Controller    |  | CSV/log pipeline |
      | edge cases    |  | repeated runs |  | key-based sorting|
      +-------+-------+  +-------+-------+  +---------+--------+
              |                  |                    |
              +------------------+--------------------+
                                 |
                                 v
                    +-------------------------+
                    | Sorting Algorithm API   |
                    | common input/statistics |
                    +------------+------------+
                                 |
       +------------+------------+-----------+-----------+-----------+
       |            |            |           |           |           |
       v            v            v           v           v           v
   Insertion    Selection     Bubble       Quick       Merge       Heap
     Sort         Sort         Sort         Sort        Sort        Sort

                    +-------------------------+
                    | Data Generator /        |
                    | Array Copy / Validator  |
                    +-------------------------+

                    +-------------------------+
                    | Measurement & Reporting |
                    | counters, timer, CSV,   |
                    | memory and I/O metrics  |
                    +-------------------------+
```

This is the intended logical design, not a claim that every component has already been implemented.

## 3. Module responsibilities

| Module | Current / intended responsibility | Final-Round direction |
|---|---|---|
| main.c | Current CLI/menu and dispatch | Retain entry point; route additional experiment modes as needed |
| sorting_algorithms.c/.h | Current algorithm implementations and statistics structure | Extend from four to six algorithms; standardize documented statistics |
| data_generator.c/.h | Current input generation, copy, print, and sortedness helpers | Retain four input classes; make seed/configuration reproducible |
| benchmark.c/.h | Current benchmark loops and CSV output | Add repeated trials, summary statistics, and six-algorithm coverage |
| test_cases.c/.h | Current hand-trace and edge-case tests | Exercise all six algorithms across applicable tests |
| real_workload.c/.h | Proposed record-level workload module | Add after data format and record representation are specified |
| measurement.c/.h | Proposed timing/resource helpers | Separate wall-clock and resource metrics from algorithm counters where practical |
| results/ | Experimental output location | Store raw CSV and derived summaries/charts |
| docs/ | Project documentation | Store design, weekly progress, and final report |

The real_workload and measurement modules are proposals, not existing files. They may be adapted to the inherited architecture.

## 4. Algorithm interface and statistics

The inherited header currently defines SortStats fields:
- comparisons: element comparisons.
- moves: memory moves / swaps / shifts, as described in the inherited header.
- time_taken: elapsed milliseconds measured by the current implementation.

A possible Final-Round structure is:

```c
typedef struct {
    unsigned long long comparisons;
    unsigned long long swaps;
    unsigned long long moves;
    double elapsed_ms;
} SortStats;
```

This is a proposal, not an implemented change. The final report must define exactly what increments each counter. A shift in Insertion Sort, an assignment in Merge Sort, and a swap in Selection/Quick/Heap Sort must not be conflated without an explicit counting convention.

Each algorithm should sort an integer array in ascending order and expose a consistent statistics interface. The existing signatures may be retained or carefully revised with all call sites updated.

## 5. Benchmark experiment model

Required comparison dimensions:
- Algorithms: Insertion, Selection, Bubble (early stop), Quick, Merge, Heap.
- Input classes: random, nearly sorted, reverse sorted, many duplicates.
- Input sizes: 100, 1,000, 10,000, 100,000.
- Repetitions: at least five trials per algorithm/input-class/size cell.

The design contains:

[
6 \times 4 \times 4 = 96 \text{ experiment cells}
]

At five trials per cell, the minimum raw timing dataset contains:

[
96 \times 5 = 480 \text{ trial records}
]

For each cell, report median, minimum, and maximum. Preserve raw trial-level measurements in CSV rather than storing only summaries.

### Fair-comparison procedure

1. Generate one source dataset for an input class and size.
2. Copy the same source data into a fresh working array for each algorithm and trial.
3. Run the algorithm.
4. Verify sorted order and, where appropriate, preservation of the input elements.
5. Record counters and timing under documented measurement boundaries.
6. Repeat at least five times and calculate median/minimum/maximum.
7. Record the random seed or retain generated input so the experiment can be reproduced.

Do not include data generation, array copying, or CSV writing in algorithm-only timing unless the measurement is explicitly labeled end-to-end.

## 6. Real-world workload design

The assignment requires one realistic workload, for example sorting at least 100,000 CSV/log records by a documented key.

```text
Input CSV/log file
       |
       v
Parse records and validate fields
       |
       v
Select documented sort key
       |
       v
Load/prepare records
       |
       v
Sort records by selected key
       |
       v
Validate key order and record preservation
       |
       v
Write sorted output
       |
       v
Report wall-clock time, peak memory, and I/O
```

Decisions to document before implementation:
- Dataset source and license/permission.
- Record schema and chosen key.
- Whether all six algorithms or a justified subset are used.
- Whether parsing and output writing are included in end-to-end time.
- How peak memory and I/O are measured on the target OS.
- How correctness and complete-record preservation are checked.

Execute the workload before reporting results. Do not insert invented timing, memory, or I/O values.

## 7. Complexity analysis plan

The final report will analyze time and auxiliary-space complexity for the actual implemented variants.

| Algorithm | Best time | Average time | Worst time | Typical auxiliary space |
|---|---:|---:|---:|---:|
| Insertion Sort | O(n) | O(n²) | O(n²) | O(1) |
| Selection Sort | O(n²) | O(n²) | O(n²) | O(1) |
| Bubble Sort with early exit | O(n) | O(n²) | O(n²) | O(1) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) | Depends on recursion/stack strategy |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | O(n) for standard array implementation |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | O(1) for in-place array implementation |

These are standard theoretical expectations for conventional variants. The report must describe the actual variants and account for implementation details such as Quick Sort pivoting and stack handling.

## 8. Proposed repository outputs

```text
results/
  benchmark_trials.csv
  benchmark_summary.csv
  real_workload_metrics.csv
  charts/

research/
  selected_paper.md

docs/
  WEEK1_PLAN.md
  SYSTEM_DESIGN.md
  WEEK2_REPORT.md
  WEEK3_REPORT.md
  WEEK4_REPORT.md
  REPORT.md
```

These are planned outputs. Create result files only when real data exists; do not commit empty result files or fabricated measurements.

## 9. Risks and controls

| Risk | Control |
|---|---|
| Inconsistent counter meanings | Define comparisons, swaps, and moves before comparing |
| Different input across algorithms | Reuse one generated source array and copy it for each run |
| Noisy timing | Use repeated trials and report median/min/max; document environment |
| Timer overhead on small arrays | Use a suitable high-resolution timer and disclose timing boundaries |
| Incorrect output | Validate sortedness and input/output element preservation |
| Non-reproducible random input | Record seed and generation parameters |
| OS-dependent memory/I/O measurements | Document tools, units, and measurement scope |
| Four-week scope pressure | Prioritize mandatory requirements; keep optional features separate |

## 10. Design acceptance criteria

The design is ready to guide implementation when:
- All six algorithms have a consistent documented interface.
- Four input classes and four input sizes are fixed.
- Benchmarking includes at least five trials per cell and raw CSV output.
- Counter semantics and timing boundaries are defined.
- Correctness tests cover all six algorithms and required edge cases.
- Real-workload data format and measurement method are specified.
- The selected research claim is measurable with the planned experiment.
