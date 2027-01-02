# Selected Research Paper and Empirical Check

## Bibliographic record

David R. Musser, “Introspective Sorting and Selection Algorithms,” *Software: Practice and Experience*, vol. 27, no. 8, pp. 983–993, 1997. DOI: [10.1002/(SICI)1097-024X(199708)27:8<983::AID-SPE117>3.0.CO;2-#](https://doi.org/10.1002/(SICI)1097-024X(199708)27:8<983::AID-SPE117>3.0.CO;2-#).

Publisher record: [Wiley Online Library](https://onlinelibrary.wiley.com/doi/abs/10.1002/%28SICI%291097-024X%28199708%2927%3A8%3C983%3A%3AAID-SPE117%3E3.0.CO%3B2-%23).

The journal citation is volume 27, issue 8, pages 983–993 (1997). Wiley's record separately lists 8 January 1999 as the first online publication date. These are different publication metadata fields and should not be treated as contradictory.

## Main idea relevant to this project

The paper discusses the trade-off between Quick Sort's strong typical performance and its O(n²) worst case. Introspective sorting limits partitioning depth and switches to an algorithm with a stronger worst-case bound when the depth limit is exceeded. Using Heap Sort as the stopper gives an O(n log n) worst-case bound while retaining Quick-Sort-like average behavior.

## Empirical claim selected for contextual verification

Musser's abstract states that Heap Sort was, on average, approximately 2–5 times slower than Quick Sort in the experimental context discussed in the paper. The paper's introduction describes this as a comparison on most inputs. This is a historical result tied to the author's implementations, test conditions, and hardware; it is not a universal performance rule.

### What this project can compare

This repository can calculate a contextual ratio from its own measurements:

`Heap Sort median time / Quick Sort median time`.

Any resulting ratio describes only the tested implementations, input, compiler, machine, operating system, and measurement method. It must not be presented as a replication of Musser's historical experiment.

### Proposed protocol

1. Use the exact same generated input copy for Quick Sort and Heap Sort for each distribution and size.
2. Run at least five trials per cell.
3. Compare median CPU times and calculate the ratio above.
4. Repeat across random, nearly sorted, reverse-sorted, and duplicate-heavy inputs before making claims across distributions.
5. Report the compiler, optimization flags, CPU, OS, random seed, and timer.
6. Discuss whether the measured ratios fall within or outside the paper's reported historical range, with methodological differences stated.

## Important limitation

This is a contextual comparison of this repository's median-of-three three-way Quick Sort and binary Heap Sort. It is **not** a direct replication of Musser's Introsort, his original implementation, or his historical hardware experiment. The project currently does not implement Introsort. The current 100,000-record workload is a deterministic synthetic workload and does not, by itself, establish a general result across multiple input distributions and sizes.

## Week 4 source verification — 28 December 2026

- The Wiley publisher record confirms the article title, author, journal, volume, issue, page range, DOI, and the separate first-online date.
- The publisher abstract and an accessible copy of the paper confirm the selected 2–5× Heap Sort versus Quick Sort statement and the depth-limit / Heap Sort fallback mechanism.
- The 2–5× figure is reported by Musser for the historical context of the paper. It must not be described as a guaranteed ratio or as a result measured by this project.
- The current project contains separate Quick Sort and Heap Sort implementations, not the hybrid Introsort algorithm.
- The project's own contextual ratio analysis is documented in `docs/WEEK3_BENCHMARK_ANALYSIS.md` and `docs/FINAL ANALYSIS.md`. Three of the four n=1,000 ratios fall within the historical 2–5× range; the reverse-sorted case is 1.16×. This is not a replication and must be interpreted with the implementation, workload, and platform limitations above.

Sources:
- [Wiley publisher record and abstract](https://onlinelibrary.wiley.com/doi/abs/10.1002/%28SICI%291097-024X%28199708%2927%3A8%3C983%3A%3AAID-SPE117%3E3.0.CO%3B2-%23)
- [Accessible copy of Musser's paper (PDF)](https://webpages.charlotte.edu/rbunescu/courses/ou/cs4040/introsort.pdf)
