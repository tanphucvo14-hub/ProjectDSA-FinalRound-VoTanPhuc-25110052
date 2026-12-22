#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "benchmark.h"
#include "test_cases.h"
#include "record_workload.h"

int main(int argc, char **argv) {
    if (argc < 2 || strcmp(argv[1], "--help") == 0) {
        puts("Sorting Algorithm Laboratory - Final Round");
        puts("Usage:");
        puts("  sorting_lab.exe --test");
        puts("  sorting_lab.exe --benchmark <raw.csv> <repetitions> [max_size]");
        puts("  sorting_lab.exe --record-workload <input.csv> <output-prefix> <records>=100000 <repetitions> [seed]");
        puts("  sorting_lab.exe --all");
        puts("max_size: 100, 250, 500, or 1000 (default: 1000)");
        return 0;
    }
    if (strcmp(argv[1], "--test") == 0) return runAllTests();
    if (strcmp(argv[1], "--benchmark") == 0) {
        const char *path = argc >= 3 ? argv[2] : "results/benchmark.csv";
        int reps = argc >= 4 ? atoi(argv[3]) : 5;
        int maxSize = argc >= 5 ? atoi(argv[4]) : 100000;
        return runBenchmarkLimited(path, reps, maxSize);
    }
    if (strcmp(argv[1], "--record-workload") == 0) {
        if (argc < 6) {
            fprintf(stderr, "Usage: sorting_lab.exe --record-workload <input.csv> <output-prefix> <records>=100000 <repetitions>\n");
            return 2;
        }
        unsigned int seed = argc >= 7 ? (unsigned int)strtoul(argv[6], NULL, 10) : 20261222U;
        return runRecordWorkload(argv[2], argv[3], atoi(argv[4]), atoi(argv[5]), seed);
    }
    if (strcmp(argv[1], "--all") == 0) {
        int testResult = runAllTests();
        if (testResult != 0) return testResult;
        return runFullBenchmark("results/benchmark.csv", 5);
    }
    fprintf(stderr, "Unknown option: %s (use --help)\n", argv[1]);
    return 2;
}
