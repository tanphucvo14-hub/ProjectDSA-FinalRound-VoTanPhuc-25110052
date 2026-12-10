#include <stdio.h>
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

static int checkCase(const int *input, int n, const char *label) {
    int expected[16], actual[16];
    if (n > 16) return 0;
    memcpy(expected, input, (size_t)n * sizeof(int));
    /* Expected is sorted with a simple reference insertion sort. */
    for (int i = 1; i < n; ++i) {
        int key = expected[i], j = i - 1;
        while (j >= 0 && expected[j] > key) { expected[j + 1] = expected[j]; --j; }
        expected[j + 1] = key;
    }
    int ok = 1;
    for (size_t a = 0; a < ALGORITHM_COUNT; ++a) {
        memcpy(actual, input, (size_t)n * sizeof(int));
        algorithms[a].fn(actual, n);
        if (memcmp(actual, expected, (size_t)n * sizeof(int)) != 0 || !isSorted(actual, n)) {
            printf("FAIL: %s / %s\n", algorithms[a].name, label);
            ok = 0;
        }
    }
    return ok;
}
int runAllTests(void) {
    const int empty[1] = {0}, one[] = {7}, sorted[] = {1,2,3,4,5};
    const int reverse[] = {5,4,3,2,1}, duplicates[] = {3,3,3,3,3};
    const int mixed[] = {5,2,4,6,1,3}, negatives[] = {-4,0,9,-2,9,1};
    int passed = 0, total = 7;
    passed += checkCase(empty, 0, "empty");
    passed += checkCase(one, 1, "single");
    passed += checkCase(sorted, 5, "sorted");
    passed += checkCase(reverse, 5, "reverse");
    passed += checkCase(duplicates, 5, "duplicates");
    passed += checkCase(mixed, 6, "mixed");
    passed += checkCase(negatives, 6, "negative values");
    printf("\nUnit tests: %d/%d cases passed across %zu algorithms.\n", passed, total, ALGORITHM_COUNT);
    return passed == total ? 0 : 1;
}
