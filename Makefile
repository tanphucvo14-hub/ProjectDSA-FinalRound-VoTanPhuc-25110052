CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
ifeq ($(OS),Windows_NT)
LDLIBS += -lpsapi
endif

SRC = src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c src/record_workload.c
TARGET = sorting_lab

.PHONY: all clean test benchmark benchmark-smoke benchmark-full-safe record-workload
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -Isrc $(SRC) -o $(TARGET) $(LDLIBS)

test: $(TARGET)
	./$(TARGET) --test

benchmark-smoke: $(TARGET)
	mkdir -p results
	./$(TARGET) --benchmark results/smoke.csv 5 1000

benchmark-full-safe: $(TARGET)
	mkdir -p results
	./$(TARGET) --benchmark results/full-safe.csv 5 1000

benchmark: benchmark-full-safe

record-workload: $(TARGET)
	mkdir -p results
	@set -e; for seed in 20261222 20261223 20261224; do \
	  ./$(TARGET) --record-workload results/log-records-100k-seed-$$seed.csv results/week3-record-workload-seed-$$seed 100000 3 $$seed; \
	done

clean:
	rm -f $(TARGET) $(TARGET).exe
