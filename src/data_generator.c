#include <stdlib.h>
#include "data_generator.h"
#include "sorting_algorithms.h"

void generateRandomArray(int a[], int n, int maxValue) {
    if (a == NULL || n <= 0 || maxValue <= 0) return;
    for (int i = 0; i < n; ++i) a[i] = rand() % maxValue;
}
void generateNearlySortedArray(int a[], int n) {
    if (a == NULL || n <= 0) return;
    for (int i = 0; i < n; ++i) a[i] = i;
    int swaps = n / 20;
    if (swaps < 1 && n > 1) swaps = 1;
    for (int k = 0; k < swaps; ++k) {
        int i = rand() % n, j = rand() % n;
        swap(&a[i], &a[j]);
    }
}
void generateReverseSortedArray(int a[], int n) {
    if (a == NULL || n <= 0) return;
    for (int i = 0; i < n; ++i) a[i] = n - i;
}
void generateManyDuplicatesArray(int a[], int n) {
    if (a == NULL || n <= 0) return;
    for (int i = 0; i < n; ++i) a[i] = rand() % 10;
}
int isSorted(const int a[], int n) {
    if (n < 0 || (n > 0 && a == NULL)) return 0;
    for (int i = 1; i < n; ++i) if (a[i - 1] > a[i]) return 0;
    return 1;
}
void copyArray(const int src[], int dst[], int n) {
    if (n <= 0 || src == NULL || dst == NULL) return;
    for (int i = 0; i < n; ++i) dst[i] = src[i];
}
