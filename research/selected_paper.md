# Selected Research Paper and Empirical Check

## Bibliographic record

David R. Musser, “Introspective Sorting and Selection Algorithms,” *Software: Practice and Experience*, vol. 27, no. 8, pp. 983–993, 1997. DOI: [10.1002/(SICI)1097-024X(199708)27:8<983::AID-SPE117>3.0.CO;2-#](https://doi.org/10.1002/(SICI)1097-024X(199708)27:8<983::AID-SPE117>3.0.CO;2-#).

Publisher record: [Wiley Online Library](https://onlinelibrary.wiley.com/doi/abs/10.1002/%28SICI%291097-024X%28199708%2927%3A8%3C983%3A%3AAID-SPE117%3E3.0.CO%3B2-%23).

The publisher identifies this as a research article in *Software: Practice and Experience*, volume 27, issue 8, pages 983–993.

## Main idea relevant to this project

The paper discusses the trade-off between Quick Sort's strong typical performance and its O(n²) worst case. It proposes introspective sorting: monitor partition depth and switch to a worst-case-safe method such as Heap Sort when partitioning becomes too deep. This gives an O(n log n) worst-case bound while retaining Quick-Sort-like behavior on typical inputs.

## Empirical claim selected for contextual verification

The paper's abstract reports that Heap Sort was, on average, approximately 2–5 times slower than Quick Sort in the author's historical experimental context. This project can test whether a similar relative difference appears for its own implementations and machine.

### Proposed protocol

1. Use the exact same generated input copy for Quick Sort and Heap Sort for each distribution and size.
2. Run at least five trials per cell.
3. Compare median CPU times and calculate the ratio:
   `Heap median time / Quick median time`.
4. Repeat across random, nearly sorted, reverse-sorted, and duplicate-heavy inputs.
5. Report the compiler, optimization flags, CPU, OS, random seed, and timer.
6. Discuss whether the measured ratios fall within or outside the paper's reported historical range.

### Important limitation

This is a contextual comparison of this repository's median-of-three three-way Quick Sort and binary Heap Sort. It is **not** a direct replication of Musser's Introsort, his original implementation, or his historical hardware experiment. The project currently does not implement Introsort. No result or agreement with the paper is claimed until the experiment is actually run.

## Verification status

- Bibliographic details: checked against the publisher record.
- Empirical comparison: pending local benchmark data.
- Interpretation: pending measured ratios and discussion of methodological differences.
