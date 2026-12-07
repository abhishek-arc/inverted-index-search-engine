CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -O2
INCLUDES  = -Iinclude
CORE_SRCS = $(filter-out src/main.cpp,$(wildcard src/*.cpp))
HEADERS   = $(wildcard include/*.h)
TARGET    = search_engine
UNIT_BIN  = unit_tests
BENCH_BIN = benchmark

.PHONY: all run test unit bench asan clean

all: $(TARGET) $(UNIT_BIN) $(BENCH_BIN)

$(TARGET): $(CORE_SRCS) src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(CORE_SRCS) src/main.cpp -o $(TARGET)

$(UNIT_BIN): $(CORE_SRCS) tests/unit_tests.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(CORE_SRCS) tests/unit_tests.cpp -o $(UNIT_BIN)

$(BENCH_BIN): $(CORE_SRCS) tests/benchmark.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(CORE_SRCS) tests/benchmark.cpp -o $(BENCH_BIN)

run: $(TARGET)
	./$(TARGET) tests/assignment5/actions.txt webpages

unit: $(UNIT_BIN)
	./$(UNIT_BIN)

bench: $(BENCH_BIN)
	./$(BENCH_BIN)

test: $(TARGET) $(UNIT_BIN)
	./$(UNIT_BIN)
	@for t in assignment4 assignment5 full; do \
		./$(TARGET) tests/$$t/actions.txt webpages > tests/$$t/actual_output.txt; \
		if diff -q tests/$$t/expected_output.txt tests/$$t/actual_output.txt > /dev/null; \
		then echo "PASS  $$t"; else echo "FAIL  $$t"; diff tests/$$t/expected_output.txt tests/$$t/actual_output.txt; exit 1; fi; \
	done

asan:
	$(CXX) -std=c++17 -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined $(INCLUDES) $(CORE_SRCS) tests/unit_tests.cpp -o $(UNIT_BIN)_asan
	./$(UNIT_BIN)_asan
	rm -f $(UNIT_BIN)_asan

clean:
	rm -f $(TARGET) $(TARGET).exe $(UNIT_BIN) $(UNIT_BIN).exe $(BENCH_BIN) $(BENCH_BIN).exe $(UNIT_BIN)_asan tests/*/actual_output.txt
