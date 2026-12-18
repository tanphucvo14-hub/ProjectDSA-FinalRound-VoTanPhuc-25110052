#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
static int compare_int(const void *x, const void *y) {
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}
static int compare_double(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}
static double median_of(double *values, int n) {
    qsort(values, (size_t)n, sizeof(double), compare_double);
    if (n % 2) return values[n / 2];
    return (values[n / 2 - 1] + values[n / 2]) / 2.0;
}

int runBenchmarkLimited(const char *path, int repetitions, int maxSize) {
    if (path == NULL || repetitions < 1 || maxSize < 100) {
        fprintf(stderr, "Invalid benchmark arguments. maxSize must be >= 100 and repetitions >= 1.\n");
        return 1;
    }
    char summaryPath[1024];
    if (snprintf(summaryPath, sizeof(summaryPath), "%s.summary.csv", path) >= (int)sizeof(summaryPath)) {
        fprintf(stderr, "Output path is too long.\n"); return 1;
    }
    FILE *raw = fopen(path, "w");
    if (!raw) { perror(path); return 1; }
    FILE *summary = fopen(summaryPath, "w");
    if (!summary) { perror(summaryPath); fclose(raw); return 1; }

    unsigned int seed = (unsigned int)time(NULL);
    srand(seed);
    fprintf(raw, "algorithm,data_type,size,run,seed,comparisons,moves,cpu_time_ms,sorted\n");
    fprintf(summary, "algorithm,data_type,size,runs,median_cpu_ms,min_cpu_ms,max_cpu_ms\n");
    int failed = 0;
    double *times = (double *)malloc((size_t)repetitions * sizeof(double));
    if (!times) { fprintf(stderr, "Cannot allocate trial-time buffer.\n"); fclose(raw); fclose(summary); return 1; }

    for (int d = 0; d < 4 && !failed; ++d) {
        for (int z = 0; z < 4 && !failed; ++z) {
            int n = sizes[z];
            if (n > maxSize) continue;
            int *base = (int *)malloc((size_t)n * sizeof(int));
            int *work = (int *)malloc((size_t)n * sizeof(int));
            int *expected = (int *)malloc((size_t)n * sizeof(int));
            if (!base || !work || !expected) {
                fprintf(stderr, "Memory allocation failed for n=%d.\n", n);
                free(base); free(work); free(expected); failed = 1; break;
            }
            generate(base, n, d);
            copyArray(base, expected, n);
            qsort(expected, (size_t)n, sizeof(int), compare_int);
            for (size_t a = 0; a < sizeof(algorithms)/sizeof(algorithms[0]) && !failed; ++a) {
                double minTime = 0.0, maxTime = 0.0;
                for (int r = 0; r < repetitions; ++r) {
                    copyArray(base, work, n);
                    SortStats s = algorithms[a].fn(work, n);
                    int sorted = isSorted(work, n);
                    int sameElements = memcmp(work, expected, (size_t)n * sizeof(int)) == 0;
                    if (s.error_code != 0 || !sorted || !sameElements) {
                        fprintf(stderr, "Algorithm failure: %s, %s, n=%d, run=%d, error=%d, sorted=%d, same_elements=%d\\n",
                            algorithms[a].name, types[d], n, r + 1, s.error_code, sorted, sameElements);
                        failed = 1; break;
                    }
                    times[r] = s.time_taken;
                    if (r == 0 || times[r] < minTime) minTime = times[r];
                    if (r == 0 || times[r] > maxTime) maxTime = times[r];
                    fprintf(raw, "%s,%s,%d,%d,%u,%llu,%llu,%.6f,true\n",
                        algorithms[a].name, types[d], n, r + 1, seed,
                        s.comparisons, s.moves, s.time_taken);
                }
                if (!failed) {
                    double med = median_of(times, repetitions);
                    fprintf(summary, "%s,%s,%d,%d,%.6f,%.6f,%.6f\n",
                        algorithms[a].name, types[d], n, repetitions, med, minTime, maxTime);
                }
            }
            free(base); free(work); free(expected);
        }
    }
    free(times);
    fclose(raw); fclose(summary);
    if (failed) {
        fprintf(stderr, "Benchmark stopped because an error was detected; inspect partial CSV files.\n");
        return 1;
    }
    printf("Raw trials: %s\nSummary statistics: %s\nRandom seed: %u\n", path, summaryPath, seed);
    return 0;
}

int runFullBenchmark(const char *csvPath, int repetitions) {
    return runBenchmarkLimited(csvPath, repetitions, 100000);
}
