#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <time.h>

typedef struct {
    long long comparisons;
    long long moves;
    double time_taken;
} SortStats;

void swap(int *a, int *b);
SortStats insertionSort(int arr[], int n);
SortStats selectionSort(int arr[], int n);
SortStats bubbleSort(int arr[], int n);
SortStats quickSort(int arr[], int n);
SortStats mergeSort(int arr[], int n);
SortStats heapSort(int arr[], int n);

#endif
