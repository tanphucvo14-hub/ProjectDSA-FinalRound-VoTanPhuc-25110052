# Oral / Live Defense Preparation

Use this as a study guide. The student should be able to answer without reading the source line by line.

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
- Why is `clock()` CPU time rather than wall-clock time?
- Why do we need at least five trials and report median/min/max?
- How are all algorithms given equivalent input data?
- What causes a ranking reversal between input distributions?
- Why must raw trial data be preserved?

## 4. Research questions

- What problem does Musser's Introsort address?
- How does introspection use Heap Sort as a fallback?
- Why is this project's Quick Sort comparison not a direct replication of Introsort?
- What experimental differences prevent a simple one-to-one comparison with a 1997 paper?

## 5. Limitations to acknowledge

- The current real CSV/log workload is not implemented.
- Wall-clock, peak-memory, and I/O measurements for that workload are not yet available.
- The full benchmark and ranking-reversal analysis require actual data.
- The project must not claim test success without a captured local or CI run.

## 6. Defense checklist

- [ ] Can build the project from a clean checkout.
- [ ] Can run all tests and explain each test group.
- [ ] Can demonstrate a small benchmark and open both CSV outputs.
- [ ] Can explain the operation-counter definitions.
- [ ] Can explain each algorithm's complexity and memory usage.
- [ ] Can explain the selected paper and the proposed empirical check.
- [ ] Can state what is incomplete and why.
- [ ] Can explain all AI-assisted work in the AI Usage Log.
