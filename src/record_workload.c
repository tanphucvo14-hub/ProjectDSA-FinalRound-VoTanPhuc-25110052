#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include "record_workload.h"
#include "sorting_algorithms.h"

#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif

typedef struct {
    int id;
    int timestamp_ms;
    int severity;
    char message[64];
} LogRecord;

typedef SortStats (*RecordSortFn)(int *, int);
typedef struct {
    const char *name;
    RecordSortFn fn;
} RecordAlgorithm;

static const RecordAlgorithm record_algorithms[] = {
    {"Quick", quickSort},
    {"Merge", mergeSort},
    {"Heap", heapSort}
};

static double monotonic_ms(void) {
#ifdef _WIN32
    LARGE_INTEGER frequency, counter;
    if (!QueryPerformanceFrequency(&frequency) || !QueryPerformanceCounter(&counter))
        return -1.0;
    return (double)counter.QuadPart * 1000.0 / (double)frequency.QuadPart;
#else
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return -1.0;
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
#endif
}

static long process_peak_rss_kb(void) {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS_EX counters;
    memset(&counters, 0, sizeof(counters));
    if (!GetProcessMemoryInfo(GetCurrentProcess(),
            (PROCESS_MEMORY_COUNTERS *)&counters, sizeof(counters))) return -1;
    return (long)(counters.PeakWorkingSetSize / 1024);
#else
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) != 0) return -1;
#if defined(__APPLE__)
    return (long)(usage.ru_maxrss / 1024);
#else
    return (long)usage.ru_maxrss;
#endif
#endif
}

static unsigned int next_random(unsigned int *state) {
    unsigned int x = *state;
    if (x == 0U) x = 0x9e3779b9U;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static int file_size_bytes(const char *path, long long *size_out) {
    struct stat info;
    if (path == NULL || size_out == NULL || stat(path, &info) != 0) return 0;
    *size_out = (long long)info.st_size;
    return 1;
}

static int generate_log_csv(const char *path, int count, unsigned int seed) {
    int *order = (int *)malloc((size_t)count * sizeof(int));
    if (order == NULL) {
        fprintf(stderr, "Cannot allocate record-order buffer.\n");
        return 0;
    }

    for (int i = 0; i < count; ++i) order[i] = i;
    unsigned int state = seed;
    for (int i = count - 1; i > 0; --i) {
        int j = (int)(next_random(&state) % (unsigned int)(i + 1));
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        perror(path);
        free(order);
        return 0;
    }

    int ok = fprintf(file, "id,timestamp_ms,severity,message\n") >= 0;
    for (int i = 0; i < count && ok; ++i) {
        int id = order[i];
        if (fprintf(file, "%d,%d,%d,event_%06d\n",
                    id, id / 10, id % 5, id) < 0) ok = 0;
    }
    if (fclose(file) != 0) ok = 0;
    free(order);
    if (!ok) fprintf(stderr, "Failed while writing input CSV: %s\n", path);
    return ok;
}

static int load_log_csv(const char *path, int count, LogRecord *records,
                        int *keys, unsigned char *seen) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        perror(path);
        return 0;
    }

    char line[256];
    int row_count = 0;
    int ok = 1;
    if (fgets(line, sizeof(line), file) == NULL) {
        fprintf(stderr, "Missing CSV header in %s.\n", path);
        ok = 0;
    } else {
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, "id,timestamp_ms,severity,message") != 0) {
            fprintf(stderr, "Invalid CSV header in %s.\n", path);
            ok = 0;
        }
    }

    while (ok && fgets(line, sizeof(line), file) != NULL) {
        LogRecord record;
        int converted = sscanf(line, "%d,%d,%d,%63[^\r\n]",
                               &record.id, &record.timestamp_ms,
                               &record.severity, record.message);
        if (converted != 4 || record.id < 0 || record.id >= count ||
            record.timestamp_ms != record.id / 10 ||
            record.severity != record.id % 5) {
            fprintf(stderr, "Invalid record at input row %d.\n", row_count + 1);
            ok = 0;
            break;
        }

        char expected_message[64];
        (void)snprintf(expected_message, sizeof(expected_message),
                       "event_%06d", record.id);
        if (strcmp(record.message, expected_message) != 0 || seen[record.id]) {
            fprintf(stderr, "Duplicate or corrupted record ID %d.\n", record.id);
            ok = 0;
            break;
        }
        if (row_count >= count) {
            fprintf(stderr, "Input contains more than %d records.\n", count);
            ok = 0;
            break;
        }

        seen[record.id] = 1U;
        records[record.id] = record;
        keys[row_count++] = record.id;
    }

    if (ok && row_count != count) {
        fprintf(stderr, "Expected %d records, read %d.\n", count, row_count);
        ok = 0;
    }
    if (ferror(file)) ok = 0;
    fclose(file);
    return ok;
}

static int validate_sorted_records(const int *keys, int count,
                                   const LogRecord *records) {
    for (int i = 0; i < count; ++i) {
        if (keys[i] != i || records[keys[i]].id != keys[i]) return 0;
        if (i > 0) {
            const LogRecord *previous = &records[keys[i - 1]];
            const LogRecord *current = &records[keys[i]];
            if (previous->timestamp_ms > current->timestamp_ms) return 0;
            if (previous->timestamp_ms == current->timestamp_ms &&
                previous->id >= current->id) return 0;
        }
    }
    return 1;
}

static int write_sorted_csv(const char *path, const int *keys, int count,
                            const LogRecord *records, long long *bytes_out) {
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        perror(path);
        return 0;
    }

    int ok = fprintf(file, "id,timestamp_ms,severity,message\n") >= 0;
    for (int i = 0; i < count && ok; ++i) {
        const LogRecord *record = &records[keys[i]];
        if (fprintf(file, "%d,%d,%d,%s\n", record->id,
                    record->timestamp_ms, record->severity,
                    record->message) < 0) ok = 0;
    }
    if (fclose(file) != 0) ok = 0;
    if (!ok || !file_size_bytes(path, bytes_out)) {
        fprintf(stderr, "Failed to write or inspect output CSV: %s\n", path);
        return 0;
    }
    return 1;
}

static double median_value(double *values, int count) {
    for (int i = 1; i < count; ++i) {
        double value = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > value) {
            values[j + 1] = values[j];
            --j;
        }
        values[j + 1] = value;
    }
    if (count % 2 != 0) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2.0;
}

int runRecordWorkload(const char *input_path, const char *output_prefix,
                      int record_count, int repetitions, unsigned int seed) {
    char raw_path[1024], summary_path[1024];

    if (input_path == NULL || output_prefix == NULL ||
        record_count < 100000 || repetitions < 1 || repetitions > 20) {
        fprintf(stderr, "Usage requires record_count >= 100000 and repetitions in [1,20].\n");
        return 2;
    }
    if (snprintf(raw_path, sizeof(raw_path), "%s.raw.csv", output_prefix) >=
            (int)sizeof(raw_path) ||
        snprintf(summary_path, sizeof(summary_path), "%s.summary.csv", output_prefix) >=
            (int)sizeof(summary_path)) {
        fprintf(stderr, "Output prefix is too long.\n");
        return 2;
    }

    printf("Generating %d shuffled log records (seed=%u)...\n", record_count, seed);
    if (!generate_log_csv(input_path, record_count, seed)) return 1;

    long long input_bytes = 0;
    if (!file_size_bytes(input_path, &input_bytes)) {
        fprintf(stderr, "Cannot determine input CSV size.\n");
        return 1;
    }

    FILE *raw = fopen(raw_path, "w");
    FILE *summary = fopen(summary_path, "w");
    if (raw == NULL || summary == NULL) {
        perror("Cannot create record workload result files");
        if (raw) fclose(raw);
        if (summary) fclose(summary);
        return 1;
    }

    fprintf(raw, "algorithm,run,records,seed,read_wall_ms,sort_wall_ms,write_wall_ms,total_wall_ms,input_bytes,output_bytes,total_io_bytes,process_peak_rss_kb,algorithm_aux_heap_bytes,validated\n");
    fprintf(summary, "algorithm,records,runs,median_total_wall_ms,min_total_wall_ms,max_total_wall_ms,median_read_wall_ms,median_sort_wall_ms,median_write_wall_ms,process_peak_rss_kb,algorithm_aux_heap_bytes,input_bytes,median_output_bytes,validated\n");

    double *total_times = (double *)malloc((size_t)repetitions * sizeof(double));
    double *read_times = (double *)malloc((size_t)repetitions * sizeof(double));
    double *sort_times = (double *)malloc((size_t)repetitions * sizeof(double));
    double *write_times = (double *)malloc((size_t)repetitions * sizeof(double));
    double *output_sizes = (double *)malloc((size_t)repetitions * sizeof(double));
    if (!total_times || !read_times || !sort_times || !write_times || !output_sizes) {
        fprintf(stderr, "Cannot allocate result buffers.\n");
        free(total_times); free(read_times); free(sort_times);
        free(write_times); free(output_sizes);
        fclose(raw); fclose(summary);
        return 1;
    }

    int failed = 0;
    for (size_t a = 0; a < sizeof(record_algorithms) / sizeof(record_algorithms[0]) && !failed; ++a) {
        double min_total = 0.0, max_total = 0.0;
        long peak_kb = -1;
        for (int run = 1; run <= repetitions && !failed; ++run) {
            double total_start = monotonic_ms();
            LogRecord *records = (LogRecord *)calloc((size_t)record_count, sizeof(LogRecord));
            int *keys = (int *)malloc((size_t)record_count * sizeof(int));
            unsigned char *seen = (unsigned char *)calloc((size_t)record_count, sizeof(unsigned char));
            if (!records || !keys || !seen) {
                fprintf(stderr, "Memory allocation failed for %d records.\n", record_count);
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            double read_start = monotonic_ms();
            int loaded = load_log_csv(input_path, record_count, records, keys, seen);
            double read_end = monotonic_ms();
            if (!loaded) {
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            double sort_start = monotonic_ms();
            SortStats stats = record_algorithms[a].fn(keys, record_count);
            double sort_end = monotonic_ms();
            if (stats.error_code != 0) {
                fprintf(stderr, "%s sort failed with error code %d.\n",
                        record_algorithms[a].name, stats.error_code);
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            int valid = validate_sorted_records(keys, record_count, records);
            if (!valid) {
                fprintf(stderr, "%s produced invalid order or lost a record.\n",
                        record_algorithms[a].name);
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            char output_path[1200];
            if (snprintf(output_path, sizeof(output_path), "%s_%s_run%d.csv",
                         output_prefix, record_algorithms[a].name, run) >=
                    (int)sizeof(output_path)) {
                fprintf(stderr, "Output file path is too long.\n");
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            long long output_bytes = 0;
            double write_start = monotonic_ms();
            int wrote = write_sorted_csv(output_path, keys, record_count,
                                         records, &output_bytes);
            double write_end = monotonic_ms();
            if (!wrote) {
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            double total_end = monotonic_ms();
            if (total_start < 0 || read_start < 0 || sort_start < 0 ||
                write_start < 0 || total_end < 0) {
                fprintf(stderr, "Monotonic clock measurement failed.\n");
                free(records); free(keys); free(seen);
                failed = 1;
                break;
            }

            double read_ms = read_end - read_start;
            double sort_ms = sort_end - sort_start;
            double write_ms = write_end - write_start;
            double total_ms = total_end - total_start;
            long current_peak = process_peak_rss_kb();
            if (current_peak > peak_kb) peak_kb = current_peak;

            total_times[run - 1] = total_ms;
            read_times[run - 1] = read_ms;
            sort_times[run - 1] = sort_ms;
            write_times[run - 1] = write_ms;
            output_sizes[run - 1] = (double)output_bytes;
            if (run == 1 || total_ms < min_total) min_total = total_ms;
            if (run == 1 || total_ms > max_total) max_total = total_ms;

            size_t algorithm_aux_heap_bytes =
                strcmp(record_algorithms[a].name, "Merge") == 0
                    ? (size_t)record_count * sizeof(int) : 0U;
            fprintf(raw, "%s,%d,%d,%u,%.6f,%.6f,%.6f,%.6f,%lld,%lld,%lld,%ld,%zu,true\n",
                    record_algorithms[a].name, run, record_count, seed,
                    read_ms, sort_ms, write_ms, total_ms, input_bytes,
                    output_bytes, input_bytes + output_bytes, current_peak,
                    algorithm_aux_heap_bytes);

            free(records); free(keys); free(seen);
        }

        if (!failed) {
            double median_total = median_value(total_times, repetitions);
            double median_read = median_value(read_times, repetitions);
            double median_sort = median_value(sort_times, repetitions);
            double median_write = median_value(write_times, repetitions);
            double median_output = median_value(output_sizes, repetitions);
            size_t algorithm_aux_heap_bytes =
                strcmp(record_algorithms[a].name, "Merge") == 0
                    ? (size_t)record_count * sizeof(int) : 0U;
            fprintf(summary, "%s,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%ld,%zu,%lld,%.0f,true\n",
                    record_algorithms[a].name, record_count, repetitions,
                    median_total, min_total, max_total, median_read,
                    median_sort, median_write, peak_kb,
                    algorithm_aux_heap_bytes, input_bytes, median_output);
        }
    }

    free(total_times); free(read_times); free(sort_times);
    free(write_times); free(output_sizes);
    fclose(raw);
    fclose(summary);

    if (failed) {
        fprintf(stderr, "Record workload stopped; inspect partial CSV files and logs.\n");
        return 1;
    }
    printf("Record workload completed: %d records, %d repetitions, seed=%u\n",
           record_count, repetitions, seed);
    printf("Input: %s (%lld bytes)\nRaw metrics: %s\nSummary: %s\n",
           input_path, input_bytes, raw_path, summary_path);
    return 0;
}
