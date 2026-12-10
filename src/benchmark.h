#ifndef BENCHMARK_H
#define BENCHMARK_H
int runFullBenchmark(const char *csvPath, int repetitions);
int runBenchmarkLimited(const char *csvPath, int repetitions, int maxSize);
#endif
