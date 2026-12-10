#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "benchmark.h"
#include "test_cases.h"

int main(int argc, char **argv) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        puts("Sorting Algorithm Laboratory - Final Round");
        puts("Usage:");
        puts("  sorting_lab.exe --test");
        puts("  sorting_lab.exe --benchmark <raw.csv> <repetitions> [max_size]");
        puts("  sorting_lab.exe --all");
        puts("max_size: 100, 1000, 10000, or 100000 (default: 100000)");
        return 0;
    }
    if (strcmp(argv[1], "--test") == 0) return runAllTests();
    if (strcmp(argv[1], "--benchmark") == 0) {
        const char *path = argc >= 3 ? argv[2] : "results/benchmark.csv";
        int reps = argc >= 4 ? atoi(argv[3]) : 5;
        int maxSize = argc >= 5 ? atoi(argv[4]) : 100000;
        return runBenchmarkLimited(path, reps, maxSize);
    }
    if (strcmp(argv[1], "--all") == 0) {
        int testResult = runAllTests();
        if (testResult != 0) return testResult;
        return runFullBenchmark("results/benchmark.csv", 5);
    }
    fprintf(stderr, "Unknown option: %s (use --help)\n", argv[1]);
    return 2;
}
