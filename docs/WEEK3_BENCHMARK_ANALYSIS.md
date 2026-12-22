# Week 2 Benchmark Analysis — Week 3 Work

**Source:** GitHub Actions run [#1 / run ID 50226587513](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513), artifact [week2-full-safe-benchmark](https://github.com/tanphucvo14-hub/ProjectDSA-FinalRound-VoTanPhuc-25110052/actions/runs/50226587513/artifacts/17195337243).  
**Artifact digest:** `sha256:3c4d4f74d3ae4683d828ed35517c5f8cd2bd73f1b03f851f61ed4c421e851feb`  
**Random seed recorded in CSV:** `1797568923`  
**Analysis status:** Initial analysis of the preserved artifact; interpret timing as environment-specific evidence, not a universal ranking.

## 1. Dataset integrity and experiment coverage

The downloaded artifact contains:

- `full-safe.csv`: 480 raw trial rows.
- `full-safe.csv.summary.csv`: 96 summary rows.
- 6 algorithms, 4 input distributions, 4 input sizes (100, 250, 500, 1,000), and 5 repetitions per algorithm/distribution/size cell.
- All 480 rows report `sorted=true`; both files have the expected row counts and no missing CSV fields.

The benchmark uses the same generated base array for all algorithms within each distribution/size cell and copies it before each run. The seed is recorded once. Therefore, the five repetitions measure timing variation on the same generated input; they are not five independently generated datasets. Comparisons and moves are consequently identical across repetitions for a given algorithm/cell.

## 2. Measurement interpretation

The program records:

- `comparisons`: instrumented key comparisons, including Quick Sort pivot-selection comparisons.
- `moves`: project-defined array writes; a swap counts as three writes. This is not a hardware instruction count.
- `cpu_time_ms`: CPU time from C `clock()`, not wall-clock elapsed time.

No peak-memory or I/O measurement is present in this artifact. The experiment is bounded to n ≤ 1,000; it does not satisfy the separate 100,000-record workload requirement.

Very short timings (especially at n=100) are sensitive to timer resolution and runner noise. Use operation counts and larger workloads to support explanations; do not over-interpret differences of a few microseconds.

## 3. Selected results at n = 1,000

Median CPU time, median comparisons, and median moves from the 5 recorded trials:

| Distribution | Algorithm | Median CPU (ms) | Comparisons | Moves |
|---|---|---:|---:|---:|
| Random | Quick (median-3, 3-way) | 0.028 | 17,258 | 24,873 |
| Random | Merge | 0.034 | 8,697 | 19,952 |
| Random | Heap | 0.057 | 16,891 | 27,333 |
| Nearly sorted | Insertion | 0.024 | 33,637 | 33,637 |
| Nearly sorted | Merge | 0.018 | 7,825 | 19,952 |
| Nearly sorted | Quick (median-3, 3-way) | 0.023 | 18,434 | 20,862 |
| Reverse sorted | Merge | 0.016 | 4,932 | 19,952 |
| Reverse sorted | Quick (median-3, 3-way) | 0.031 | 29,632 | 37,692 |
| Reverse sorted | Heap | 0.036 | 15,965 | 24,948 |
| Many duplicates | Quick (median-3, 3-way) | 0.008 | 5,375 | 6,723 |
| Many duplicates | Merge | 0.021 | 8,507 | 19,952 |
| Many duplicates | Heap | 0.035 | 15,798 | 24,792 |

The quadratic algorithms show the expected large operation counts at n=1,000. For example, Selection Sort performs exactly 499,500 key comparisons for every distribution, consistent with its fixed nested scan. Insertion Sort's comparison count rises to 499,500 on reverse-sorted input, while its nearly-sorted count is much lower. Bubble Sort with early exit still performs many comparisons on these generated inputs, even when its move count falls on nearly-sorted data.

## 4. Ranking reversal: Quick Sort versus Merge Sort

A measurable ranking reversal appears at n=1,000:

| Input distribution | Quick median (ms) | Merge median (ms) | Faster in this run |
|---|---:|---:|---|
| Random | 0.028 | 0.034 | Quick |
| Nearly sorted | 0.023 | 0.018 | Merge |
| Reverse sorted | 0.031 | 0.016 | Merge |
| Many duplicates | 0.008 | 0.021 | Quick |

This is evidence that the observed runtime ordering depends on the input distribution. It is not proof that one algorithm is generally faster. The three-way partition in this Quick Sort handles duplicate-heavy data particularly well in this sample, while Merge Sort has lower measured time on the nearly-sorted and reverse-sorted arrays in this run.

The operation counters add context: for reverse-sorted n=1,000, Merge records 4,932 comparisons versus Quick's 29,632; for many duplicates, Quick records 5,375 versus Merge's 8,507. These counts help explain the measured pattern, but they do not directly predict elapsed time because data movement, recursion, memory access, and implementation overhead differ.

## 5. Contextual check against Musser (1997)

The selected paper by David R. Musser, “Introspective Sorting and Selection Algorithms” (1997), reports a historical average comparison in which Heap Sort was approximately 2–5 times slower than Quick Sort in the author's experimental context.

For this repository at n=1,000, the observed ratio `Heap median CPU / Quick median CPU` is:

| Distribution | Heap / Quick ratio |
|---|---:|
| Random | 2.04× |
| Nearly sorted | 2.04× |
| Reverse sorted | 1.16× |
| Many duplicates | 4.38× |

Three of the four measured ratios fall within the paper's reported 2–5× range; reverse-sorted input does not. This is only a contextual comparison, not a reproduction of Musser's experiment. This project uses its own median-of-three, three-way Quick Sort and binary Heap Sort, a different compiler/runner environment, and a small bounded dataset. It does not implement Introsort.

## 6. Limitations and next experiments

1. The full-safe matrix uses only 100, 250, 500, and 1,000 elements. Extend the experimental program carefully for the separate realistic 100,000+ record workload rather than assuming this artifact covers it.
2. The five repetitions reuse one generated base input per cell. A stronger follow-up can use multiple independent seeds, while preserving matched inputs across algorithms.
3. CPU time from `clock()` is not wall-clock time. Add a separate monotonic wall-clock measurement for the record-level workload and document the platform-specific implementation.
4. Peak memory and I/O are not measured yet. Instrument these separately and explain exactly what is included.
5. The single runner environment and one seed limit generalization. Record CPU, RAM, OS, compiler version, flags, and date for the next experiment.
6. Do not claim a ranking reversal outside the observed n=1,000 cases unless the new experiment reproduces it.

## 7. Reproduction and provenance

The original artifact is retained by GitHub Actions with the workflow run and artifact ID linked above. Its configured retention expiry is 18 March 2027. Preserve a local copy and/or commit the raw CSVs into the designated evidence location only if repository size and course policy permit.

Analysis was generated from the downloaded CSV artifact. The student should independently inspect the source CSVs, understand the counter definitions, and be prepared to explain the limitations during the oral defense.
