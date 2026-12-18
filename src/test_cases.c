#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sorting_algorithms.h"
#include "data_generator.h"
#include "test_cases.h"

typedef SortStats (*SortFn)(int *, int);
typedef struct { const char *name; SortFn fn; } Algorithm;
static const Algorithm algorithms[] = {
    {"Insertion", insertionSort}, {"Selection", selectionSort},
    {"Bubble", bubbleSort}, {"Quick", quickSort},
    {"Merge", mergeSort}, {"Heap", heapSort}
};
#define ALGORITHM_COUNT (sizeof(algorithms) / sizeof(algorithms[0]))

static void referenceSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}
static int checkCase(const int *input, int n, const char *label) {
    int expected[256], actual[256];
    if (n < 0 || n > 256) return 0;
    memcpy(expected, input, (size_t)n * sizeof(int));
    referenceSort(expected, n);
    int ok = 1;
    for (size_t a = 0; a < ALGORITHM_COUNT; ++a) {
        memcpy(actual, input, (size_t)n * sizeof(int));
        SortStats stats = algorithms[a].fn(actual, n);
        if (stats.error_code != 0 ||
            memcmp(actual, expected, (size_t)n * sizeof(int)) != 0 ||
            !isSorted(actual, n)) {
            printf("FAIL: %s / %s (error=%d)\n",
                algorithms[a].name, label, stats.error_code);
            ok = 0;
        }
    }
    return ok;
}
static int checkInvalidArguments(void) {
    int failures = 0;
    for (size_t a = 0; a < ALGORITHM_COUNT; ++a) {
        SortStats negative = algorithms[a].fn(NULL, -1);
        SortStats nullPositive = algorithms[a].fn(NULL, 1);
        SortStats nullEmpty = algorithms[a].fn(NULL, 0);
        if (negative.error_code == 0) {
            printf("FAIL: %s accepted negative length\n", algorithms[a].name);
            ++failures;
        }
        if (nullPositive.error_code == 0) {
            printf("FAIL: %s accepted NULL with positive length\n", algorithms[a].name);
            ++failures;
        }
        if (nullEmpty.error_code != 0) {
            printf("FAIL: %s rejected NULL with zero length\n", algorithms[a].name);
            ++failures;
        }
    }
    return failures == 0;
}

static int checkGeneratedDistributions(void) {
    int data[256];
    int ok = 1;
    srand(20261211U);
    generateRandomArray(data, 256, 1000000);
    ok &= checkCase(data, 256, "random distribution");
    generateNearlySortedArray(data, 256);
    ok &= checkCase(data, 256, "nearly-sorted distribution");
    generateReverseSortedArray(data, 256);
    ok &= checkCase(data, 256, "reverse-sorted distribution");
    generateManyDuplicatesArray(data, 256);
    ok &= checkCase(data, 256, "many-duplicates distribution");
    return ok;
}

int runAllTests(void) {
    const int empty[1] = {0}, one[] = {7}, sorted[] = {1,2,3,4,5};
    const int reverse[] = {5,4,3,2,1}, duplicates[] = {3,3,3,3,3};
    const int mixed[] = {5,2,4,6,1,3}, negatives[] = {-4,0,9,-2,9,1};
    int randomData[256];
    unsigned int seed = 20261210U;
    srand(seed);
    for (int i = 0; i < 256; ++i) randomData[i] = (rand() % 101) - 50;

    int passed = 0, total = 10;
    passed += checkCase(empty, 0, "empty");
    passed += checkCase(one, 1, "single");
    passed += checkCase(sorted, 5, "already sorted");
    passed += checkCase(reverse, 5, "reverse sorted");
    passed += checkCase(duplicates, 5, "all duplicates");
    passed += checkCase(mixed, 6, "mixed values");
    passed += checkCase(negatives, 6, "negative values");
    passed += checkCase(randomData, 256, "deterministic random / duplicate values");
    passed += checkGeneratedDistributions();
    passed += checkInvalidArguments();

    printf("\nUnit tests: %d/%d test groups passed across %zu algorithms.\n",
        passed, total, ALGORITHM_COUNT);
    printf("Deterministic random-test seed: %u\n", seed);
    printf("Generated-distribution seed: 20261211\n");
    return passed == total ? 0 : 1;
}
