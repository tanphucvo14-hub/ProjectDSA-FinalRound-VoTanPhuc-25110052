#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "benchmark.h"
#include "test_cases.h"

int main(int argc, char **argv) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        puts("Sorting Algorithm Laboratory - Final Round");
        puts("Usage: ./sorting_lab --test | --benchmark [csv_path] [repetitions] | --all");
        return 0;
    }
    if (strcmp(argv[1], "--test") == 0) return runAllTests();
    if (strcmp(argv[1], "--benchmark") == 0) {
        const char *path = argc >= 3 ? argv[2] : "results/benchmark.csv";
        int reps = argc >= 4 ? atoi(argv[3]) : 5;
        return runFullBenchmark(path, reps);
    }
    if (strcmp(argv[1], "--all") == 0) {
        int testResult = runAllTests();
        int benchmarkResult = runFullBenchmark("results/benchmark.csv", 5);
        return testResult || benchmarkResult;
    }
    fprintf(stderr, "Unknown option: %s (use --help)\n", argv[1]);
    return 2;
}
