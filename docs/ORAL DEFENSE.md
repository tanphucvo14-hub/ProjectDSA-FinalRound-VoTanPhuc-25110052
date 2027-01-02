# Oral / Live Defense Preparation

## 1. Project objective

- Why compare algorithms rather than simply use one sorting function?
- How can input distribution change practical runtime?
- What is the difference between asymptotic complexity and measured runtime?

## 2. Algorithm questions

For each of the six algorithms, be prepared to explain:
- Main idea and invariant.
- Best, average, and worst time complexity.
- Auxiliary-space complexity.
- Stability and whether the current implementation is in-place.
- Behavior on sorted, reverse-sorted, and duplicate-heavy input.

Specific implementation questions:
- Why does Bubble Sort stop early?
- Why does Selection Sort still perform Θ(n²) comparisons on sorted input?
- What does median-of-three mean in this Quick Sort?
- Why does three-way partitioning help with many duplicate keys?
- Why does Merge Sort need an auxiliary array?
- Why is bottom-up heap construction O(n), even though one sift-down can take O(log n)?

## 3. Measurement questions

- What does the `comparisons` counter include and exclude?
- What exactly does `moves` count?
- Why is `clock()` CPU time rather than wall-clock time in the integer-array benchmark?
- Why do we need repeated trials and report median/min/max?
- How are all algorithms given equivalent input data?
- What causes a ranking reversal between input distributions?
- Why must raw trial data be preserved?
- How do the CSV workload's read, sort, write, and total wall-clock phases differ from the integer-array benchmark's CPU-time measurement?

## 4. 100,000-record CSV workload

The repository implements a synthetic CSV/log-like workload with 100,000 records. The program sorts integer record IDs indirectly using the logical key `(timestamp_ms ASC, id ASC)`, then writes the corresponding complete records.

The revised local Windows workload uses seed `20261222` and five repetitions each for Quick, Merge, and Heap Sort. Its raw CSV has 15 columns, including comparisons and moves. The preserved summary reports median total wall times of 147.8251 ms (Quick), 148.9185 ms (Merge), and 151.6151 ms (Heap).

Independent validation evidence covers 15 generated output files. Each has 100,000 rows, zero duplicate/missing/unknown IDs, zero content mismatches, and the expected ordering. Overall result: 15/15 PASS.

Limitations to explain accurately:
- The workload data is synthetic, not an external real-world/openly licensed dataset.
- `process_peak_rss_kb` is a process-lifetime high-water mark across sequential runs, not isolated per-algorithm RSS.
- Input/output byte counts are logical file sizes, not physical disk-I/O counters.
- Output validation proves record preservation and ordering, not performance superiority.

## 5. Research questions

- What problem does Musser's Introsort address?
- How does introspection use Heap Sort as a fallback?
- Why is this project's Quick Sort comparison not a direct replication of Introsort?
- What experimental differences prevent a simple one-to-one comparison with a 1997 paper?

## 6. Live modification practice

The rubric's SORT task family includes:
- Change the pivot rule and predict the effect on comparisons before running.
- Make the sort descending.
- Sort records by a second key while preserving stability.
- Diagnose a flipped comparison or index bound using tests and a hand trace.

Practice these changes on a separate working copy or branch. Do not modify the submitted main branch during rehearsal unless the change is intentionally adopted, tested, and documented.

## 7. Ten-question self-quiz

Use [DEFENSE_QA.md](DEFENSE_QA.md) for ten project-specific practice questions and concise reference answers. The student should verify the answers against the source and practice explaining them without reading.

## 8. Defense checklist

- [ ] Build the project from a clean checkout.
- [ ] Run all tests and explain each test group.
- [ ] Demonstrate a small benchmark and open both CSV outputs.
- [ ] Explain the operation-counter definitions.
- [ ] Explain each algorithm's complexity, stability, and memory usage.
- [ ] Explain the selected paper and distinguish it from this project's implementation.
- [ ] Reproduce and explain the 100,000-record workload and its 15/15 independent validation.
- [ ] State dataset and resource-measurement limitations accurately.
- [ ] Explain the hardest bug or dead end encountered.
- [ ] Explain all AI-assisted work recorded in the AI Usage Log.
- [ ] Complete a live modification without AI or web search, as required by the rubric.
