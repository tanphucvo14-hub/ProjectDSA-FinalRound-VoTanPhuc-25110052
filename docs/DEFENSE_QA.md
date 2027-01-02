# Oral Defense Self-Quiz — Sorting Algorithm Laboratory

**Purpose:** Prepare for the rubric's individual 12–15 minute oral defense. These are practice questions and concise reference answers, not a script to memorize. The student must be able to explain each answer, point to the relevant source, and trace examples without AI or notes during the actual defense.

## 1. Why are six sorting algorithms compared instead of using one library sort?

The project is an algorithm laboratory, so its purpose is to compare design choices, correctness, complexity, operation counts, and behavior across input distributions. The six implementations are Insertion, Selection, Bubble with early exit, Quick, Merge, and Heap Sort. A library sort would hide the core algorithm implementation that the course is assessing.

## 2. What is the main invariant of Insertion Sort, and why is it stable?

At the start of each outer-loop iteration, the prefix before index i is sorted. The current key is inserted into its correct position by shifting larger elements one position right. It is stable because the loop shifts only when a[j] > key; equal elements are not moved past one another.

## 3. Why does Selection Sort still take Θ(n²) comparisons on already sorted input?

For each position i, Selection Sort scans the entire remaining suffix to find its minimum. The number of comparisons is fixed at (n-1) + (n-2) + ... + 1 = n(n-1)/2, regardless of initial order. It may perform fewer swaps when the input is already sorted, but its comparison count remains quadratic. The implementation is not stable in general because swapping a distant minimum can change the relative order of equal keys.

## 4. What does the early-exit optimization in Bubble Sort do?

Each pass compares adjacent elements and swaps an inverted pair. A changed flag records whether any swap occurred. If a full pass makes no swap, the array is already sorted and the algorithm stops. This gives O(n) best-case time on already sorted input, while average and worst cases remain O(n²). The implementation is stable because it swaps only when the left value is strictly greater than the right value.

## 5. Explain the Quick Sort pivot and three-way partition used in this project.

The implementation selects the median of the first, middle, and last elements as the pivot. It then partitions the active range into three regions: values less than the pivot, values equal to the pivot, and values greater than the pivot. The lt, i, and gt indices delimit those regions. This handles duplicate-heavy data efficiently because the equal region is not recursively sorted again. The algorithm recurses into the smaller outer partition and iterates over the larger one, keeping recursion-stack depth O(log n), even though worst-case time can still be O(n²). This implementation is not stable.

## 6. Why does Merge Sort need extra memory, and why is its merge stable?

Merge Sort recursively divides the array, sorts each half, and merges the sorted halves using a temporary array. Its time complexity is O(n log n) in best, average, and worst cases. The temporary array requires O(n) auxiliary space, with O(log n) recursion depth. The merge chooses from the left half when values are equal (<=), preserving the original relative order of equal elements, so this implementation is stable.

## 7. Why is bottom-up heap construction O(n), although one sift-down can take O(log n)?

Most nodes are near the leaves and can move only a small distance. Only a small number of nodes are near the root and can move far. Summing the possible sift-down work across all node heights gives O(n), not O(n log n). Repeatedly moving the maximum to the end and restoring the heap takes O(n log n) overall. Heap Sort is in-place with O(1) auxiliary array space, but it is not stable.

## 8. What exactly do the project's comparisons and moves counters mean?

Comparisons counts key-to-key comparisons made by the algorithm; loop/index checks are excluded. Quick Sort includes median-of-three pivot comparisons. Moves counts writes to array elements; an in-place swap counts as three writes. Merge Sort counts writes into its temporary array and writes back to the input. These are software-defined counters, not CPU instruction counts or physical memory-bus transactions.

## 9. What does the 100,000-record experiment measure, and what are its limitations?

The workload generates 100,000 synthetic CSV log-like records and sorts integer record IDs indirectly by (timestamp_ms ASC, id ASC). It measures read, sort, write, and total wall-clock time, process peak RSS, logical input/output file sizes, comparisons, and moves. The revised Windows run has five repetitions each for Quick, Merge, and Heap Sort. All 15 generated output files passed independent checks. The data is synthetic; RSS is a process-lifetime high-water mark rather than isolated per-algorithm peak memory; and file sizes are logical I/O, not physical disk counters.

## 10. What is the relationship between Quick Sort and Heap Sort in Musser's Introsort paper, and what did this project establish?

Musser's Introsort monitors Quick Sort partition depth and switches to Heap Sort when depth exceeds a limit, preserving good typical behavior while preventing Quick Sort's quadratic worst case. This project implements separate Quick Sort and Heap Sort algorithms, not Introsort. The Week 2 n=1,000 benchmark gives Heap/Quick median CPU-time ratios of 2.04×, 2.04×, 1.16×, and 4.38× for random, nearly-sorted, reverse-sorted, and duplicate-heavy inputs respectively. Three ratios fall within Musser's historical 2–5× range; reverse-sorted does not. This is a contextual comparison, not a reproduction of the paper.

## Live-modification practice

The rubric's SORT family may ask for a pivot change, descending order, a second sort key while preserving stability, or a deliberately introduced comparison/index bug.

Practice predict-then-run:
1. State the expected effect before changing code.
2. Make the smallest change.
3. Add or update a test that would fail before the change.
4. Run the test and explain the result.
5. Revert the practice change unless it is deliberately adopted and fully verified.

For a stability demonstration, use records with equal primary keys but distinguishable original positions. Explain why stable algorithms preserve the original relative order and why the current Selection, Quick, and Heap implementations do not guarantee it.
