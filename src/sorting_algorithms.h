#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <time.h>

typedef struct {
    unsigned long long comparisons;
    unsigned long long moves;
    double time_taken; /* CPU time in milliseconds; not wall-clock time. */
    int error_code;    /* 0 = success; non-zero = algorithm could not complete. */
} SortStats;

/* moves counts array-element writes; a swap is counted as three writes. */
void swap(int *a, int *b);
SortStats insertionSort(int arr[], int n);
SortStats selectionSort(int arr[], int n);
SortStats bubbleSort(int arr[], int n);
SortStats quickSort(int arr[], int n);
SortStats mergeSort(int arr[], int n);
SortStats heapSort(int arr[], int n);

#endif
