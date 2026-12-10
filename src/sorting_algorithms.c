#include <stdlib.h>
#include "sorting_algorithms.h"

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

static double elapsed_ms(clock_t start, clock_t end) {
    return 1000.0 * (double)(end - start) / CLOCKS_PER_SEC;
}

SortStats insertionSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            ++s.comparisons;
            if (a[j] <= key) break;
            a[j + 1] = a[j]; ++s.moves; --j;
        }
        a[j + 1] = key; ++s.moves;
    }
    s.time_taken = elapsed_ms(t, clock());
    return s;
}

SortStats selectionSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    for (int i = 0; i < n - 1; ++i) {
        int min = i;
        for (int j = i + 1; j < n; ++j) {
            ++s.comparisons;
            if (a[j] < a[min]) min = j;
        }
        if (min != i) { swap(&a[i], &a[min]); s.moves += 3; }
    }
    s.time_taken = elapsed_ms(t, clock());
    return s;
}

SortStats bubbleSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    for (int i = 0; i < n - 1; ++i) {
        int changed = 0;
        for (int j = 0; j < n - i - 1; ++j) {
            ++s.comparisons;
            if (a[j] > a[j + 1]) {
                swap(&a[j], &a[j + 1]); s.moves += 3; changed = 1;
            }
        }
        if (!changed) break;
    }
    s.time_taken = elapsed_ms(t, clock());
    return s;
}

/* Median-of-three pivot + three-way partition: duplicate-heavy inputs avoid
   the quadratic behavior of a two-way Lomuto partition. */
static int median3(int x, int y, int z) {
    if (x < y) return (y < z) ? y : ((x < z) ? z : x);
    return (x < z) ? x : ((y < z) ? z : y);
}
static void quick3(int a[], int lo, int hi, SortStats *s) {
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        int pivot = median3(a[lo], a[mid], a[hi]);
        int lt = lo, i = lo, gt = hi;
        while (i <= gt) {
            ++s->comparisons;
            if (a[i] < pivot) {
                if (i != lt) { swap(&a[i], &a[lt]); s->moves += 3; }
                ++i; ++lt;
            } else {
                ++s->comparisons;
                if (a[i] > pivot) {
                    if (i != gt) { swap(&a[i], &a[gt]); s->moves += 3; }
                    --gt;
                } else ++i;
            }
        }
        if (lt - lo < hi - gt) {
            quick3(a, lo, lt - 1, s); lo = gt + 1;
        } else {
            quick3(a, gt + 1, hi, s); hi = lt - 1;
        }
    }
}
SortStats quickSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    if (n > 1) quick3(a, 0, n - 1, &s);
    s.time_taken = elapsed_ms(t, clock());
    return s;
}

static void merge(int a[], int tmp[], int left, int mid, int right, SortStats *s) {
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        ++s->comparisons;
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else tmp[k++] = a[j++];
        ++s->moves;
    }
    while (i <= mid) { tmp[k++] = a[i++]; ++s->moves; }
    while (j <= right) { tmp[k++] = a[j++]; ++s->moves; }
    for (i = left; i <= right; ++i) { a[i] = tmp[i]; ++s->moves; }
}
static void mergeRec(int a[], int tmp[], int left, int right, SortStats *s) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeRec(a, tmp, left, mid, s);
    mergeRec(a, tmp, mid + 1, right, s);
    merge(a, tmp, left, mid, right, s);
}
SortStats mergeSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    if (n > 1) {
        int *tmp = (int *)malloc((size_t)n * sizeof(int));
        if (tmp) { mergeRec(a, tmp, 0, n - 1, &s); free(tmp); }
    }
    s.time_taken = elapsed_ms(t, clock());
    return s;
}

static void siftDown(int a[], int root, int size, SortStats *s) {
    while (root * 2 + 1 < size) {
        int child = root * 2 + 1;
        if (child + 1 < size) {
            ++s->comparisons;
            if (a[child] < a[child + 1]) ++child;
        }
        ++s->comparisons;
        if (a[root] >= a[child]) return;
        swap(&a[root], &a[child]); s->moves += 3;
        root = child;
    }
}
SortStats heapSort(int a[], int n) {
    SortStats s = {0, 0, 0.0};
    clock_t t = clock();
    for (int i = n / 2 - 1; i >= 0; --i) siftDown(a, i, n, &s);
    for (int end = n - 1; end > 0; --end) {
        swap(&a[0], &a[end]); s.moves += 3;
        siftDown(a, 0, end, &s);
    }
    s.time_taken = elapsed_ms(t, clock());
    return s;
}
