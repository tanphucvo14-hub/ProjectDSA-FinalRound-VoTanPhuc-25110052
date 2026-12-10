CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
SRC = src/main.c src/sorting_algorithms.c src/data_generator.c src/test_cases.c src/benchmark.c
TARGET = sorting_lab

.PHONY: all clean test benchmark
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -Isrc $(SRC) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) --test

benchmark: $(TARGET)
	mkdir -p results
	./$(TARGET) --benchmark results/benchmark.csv 5

clean:
	rm -f $(TARGET)
