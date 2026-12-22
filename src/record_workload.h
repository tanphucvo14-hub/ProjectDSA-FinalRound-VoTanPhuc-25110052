#ifndef RECORD_WORKLOAD_H
#define RECORD_WORKLOAD_H

int runRecordWorkload(const char *input_path, const char *output_prefix,
                      int record_count, int repetitions, unsigned int seed);

#endif
