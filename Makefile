CXX ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
BUILD=build
all: $(BUILD)/island_bridge $(BUILD)/benchmark
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/island_bridge: src/main.cpp src/planner.cpp include/planner.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -Iinclude src/main.cpp src/planner.cpp -o $@
$(BUILD)/benchmark: benchmarks/benchmark.cpp src/planner.cpp include/planner.h | $(BUILD)
	$(CXX) $(CXXFLAGS) -Iinclude benchmarks/benchmark.cpp src/planner.cpp -o $@
test: $(BUILD)/island_bridge
	python3 tests/run_tests.py
bench: all
	python3 benchmarks/run_benchmarks.py
clean:
	rm -rf $(BUILD)
.PHONY: all test bench clean
