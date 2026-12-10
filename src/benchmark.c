#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "benchmark.h"
#include "sorting_algorithms.h"
#include "data_generator.h"

typedef SortStats (*SortFn)(int *, int);
typedef struct { const char *name; SortFn fn; } Algorithm;
static const Algorithm algorithms[] = {
    {"Insertion", insertionSort}, {"Selection", selectionSort},
    {"Bubble_EarlyExit", bubbleSort}, {"Quick_Median3_3Way", quickSort},
    {"Merge", mergeSort}, {"Heap", heapSort}
};
static const char *types[] = {"random", "nearly_sorted", "reverse_sorted", "many_duplicates"};
static const int sizes[] = {100, 1000, 10000, 100000};

static void generate(int *a, int n, int type) {
    if (type == 0) generateRandomArray(a, n, 1000000);
    else if (type == 1) generateNearlySortedArray(a, n);
    else if (type == 2) generateReverseSortedArray(a, n);
    else generateManyDuplicatesArray(a, n);
}
int runFullBenchmark(const char *path, int repetitions) {
    if (repetitions < 1) return 1;
    FILE *f = fopen(path, "w");
    if (!f) { perror(path); return 1; }
    fprintf(f, "algorithm,data_type,size,run,comparisons,moves,time_ms,sorted\n");
    srand((unsigned int)time(NULL));
    int failed = 0;
    for (int d = 0; d < 4; ++d) {
        for (int z = 0; z < 4; ++z) {
            int n = sizes[z];
            int *base = malloc((size_t)n * sizeof(int));
            int *work = malloc((size_t)n * sizeof(int));
            if (!base || !work) {
                fprintf(stderr, "Memory allocation failed for n=%d\n", n);
                free(base); free(work); fclose(f); return 1;
            }
            generate(base, n, d);
            for (size_t a = 0; a < sizeof(algorithms)/sizeof(algorithms[0]); ++a) {
                for (int r = 1; r <= repetitions; ++r) {
                    copyArray(base, work, n);
                    SortStats s = algorithms[a].fn(work, n);
                    int sorted = isSorted(work, n);
                    if (!sorted) failed = 1;
                    fprintf(f, "%s,%s,%d,%d,%lld,%lld,%.6f,%s\n",
                        algorithms[a].name, types[d], n, r,
                        s.comparisons, s.moves, s.time_taken, sorted ? "true" : "false");
                }
            }
            free(base); free(work);
        }
    }
    fclose(f);
    printf("Benchmark written to %s (%d repetitions per cell).\n", path, repetitions);
    return failed;
}
