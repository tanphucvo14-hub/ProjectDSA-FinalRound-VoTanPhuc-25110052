# Final Experimental Analysis

**Project:** Sorting Algorithm Laboratory — Final Round  
**Analysis basis:** Preserved Week 2 integer-array benchmark artifact and revised Week 3 local Windows 100,000-record workload.  
**Evidence index:** [Week 3 evidence](../evidence/week-3/README.md).

## 1. Experiment separation and environment

Two different experiments are reported here. Their timings must not be pooled.

### Week 2 integer-array benchmark

- Coverage: 6 algorithms × 4 distributions × 4 sizes (100, 250, 500, 1,000) × 5 repetitions.
- Raw rows: 480; summary groups: 96.
- Recorded seed: `1797568923`.
- Timer: C `clock()`, measuring process CPU time.
- The preserved artifact is linked from [GitHub Actions run 50226587513](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513), artifact [17195337243](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243).

The detailed CPU/runner environment metadata should be taken from the preserved artifact's environment snapshot. CPU model and RAM are not restated here because they are not established by the summary data alone.

### Week 3 local Windows CSV workload

- OS: Windows PowerShell / MSYS2 GCC environment.
- Compiler: GCC 15.2.0.
- Flags: `-std=c11 -O2 -Wall -Wextra -Wpedantic`; Windows build linked with `-lpsapi`.
- Input: 100,000 synthetic log-like records, seed `20261222`.
- Repetitions: 5 each for Quick, Merge, and Heap Sort.
- Timer: monotonic wall-clock phase measurements.
- Raw and summary evidence: [raw CSV](../evidence/week-3/windows/week3-final-15col.raw.csv) and [summary CSV](../evidence/week-3/windows/week3-final-15col.summary.csv).

## 2. Ranking reversal — Week 2 benchmark

At n = 1,000, the relative median CPU-time ranking of Quick Sort and Merge Sort changes with the input distribution.

| Distribution | Quick median (ms) | Merge median (ms) | Faster in this run |
|---|---:|---:|---|
| Random | 0.028 | 0.034 | Quick |
| Nearly sorted | 0.023 | 0.018 | Merge |
| Reverse sorted | 0.031 | 0.016 | Merge |
| Many duplicates | 0.008 | 0.021 | Quick |

This is a measured ranking reversal: Quick is faster in the random and duplicate-heavy cases, while Merge is faster in the nearly-sorted and reverse-sorted cases. The result is specific to the tested implementations, generated inputs, and benchmark environment; it is not a universal rule.

## 3. Operation counts and theoretical expectations

The Week 2 benchmark's operation counters are project-defined:
- `comparisons`: key comparisons, including Quick Sort median-of-three pivot comparisons; loop/index checks are excluded.
- `moves`: writes to array elements; an in-place swap counts as three writes.

Examples at n = 1,000:
- Selection Sort records 499,500 comparisons for every distribution, consistent with its fixed nested scan and Θ(n²) comparison count.
- Insertion Sort records 499,500 comparisons on reverse-sorted input, while its nearly-sorted case is substantially lower.
- On reverse-sorted input, Merge records 4,932 comparisons versus Quick's 29,632.
- On duplicate-heavy input, Quick records 5,375 comparisons versus Merge's 8,507.

The Week 3 100,000-record workload provides a separate measured view:

| Algorithm | Median comparisons | Median moves | Median sort time (ms) | Median total wall time (ms) |
|---|---:|---:|---:|---:|
| Quick Sort | 2,920,858 | 4,413,873 | 8.4832 | 147.8251 |
| Merge Sort | 1,536,231 | 3,337,856 | 8.9573 | 148.9185 |
| Heap Sort | 3,019,651 | 4,725,297 | 9.6838 | 151.6151 |

For this synthetic workload, Merge has the lowest instrumented comparisons and moves, while Quick has the lowest median sort-phase and total wall time. Total time includes reading and writing CSV records, so it is not an isolated sorting-kernel measurement.

## 4. Contextual comparison with Musser (1997)

Musser's paper reports a historical Heap Sort / Quick Sort performance gap of approximately 2–5× in its experimental context. From the Week 2 n=1,000 medians, the ratios `Heap median CPU / Quick median CPU` are:

| Distribution | Heap / Quick ratio |
|---|---:|
| Random | 2.04× |
| Nearly sorted | 2.04× |
| Reverse sorted | 1.16× |
| Many duplicates | 4.38× |

Three of the four ratios fall within the historical 2–5× range; reverse-sorted input does not. This is a contextual comparison only. The project uses a median-of-three, three-way Quick Sort and binary Heap Sort, not Musser's Introsort. Compiler, hardware, code, and input conditions differ, so the result is not a reproduction of the 1997 experiment.

## 5. Correctness and workload validation

The revised Windows workload produced 15 output CSVs: five per algorithm. The independent validation CSV/report records:
- 100,000 rows in each output.
- Zero duplicate IDs, missing IDs, unknown IDs, and content mismatches.
- Timestamp ascending order and ID ascending order for timestamp ties.
- Overall result: **15/15 PASS**.

See [output-validation-15runs.csv](../evidence/week-3/windows/output-validation-15runs.csv) and [validation-report-15runs.txt](../evidence/week-3/windows/validation-report-15runs.txt).

## 6. Limitations

1. The 100,000-record dataset is generated synthetically; it is not an external real-world or openly licensed dataset.
2. Week 2 CPU-time measurements and Week 3 wall-clock workload measurements are different metrics and must not be directly compared.
3. `process_peak_rss_kb` is a process-lifetime high-water mark across sequential runs, not isolated per-algorithm peak RSS.
4. Input/output byte counts are logical CSV file sizes, not physical disk-I/O counters.
5. The operation counters are software instrumentation, not hardware instruction or memory-bus counters.
6. Five repetitions on one generated base input per Week 2 cell and one local Windows workload seed limit generalization.
7. The Knuth discussion should compare clearly defined operation-count concepts; this project must not claim its `moves` counter is identical to Knuth's accounting without aligning definitions.

## 7. Conclusions

The preserved experiments demonstrate that input distribution can change the observed ordering of sorting algorithms. The 100,000-record workload also shows that fewer instrumented comparisons do not automatically imply the lowest end-to-end wall-clock time, because reading and writing records contribute substantially to total duration.

The data supports conclusions about these implementations and these test conditions only. The project should disclose the synthetic dataset and resource-measurement limitations rather than overstate the findings.
