CXX ?= g++
CC ?= gcc
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Ieuler -Isingleton $(EXTRA)
CFLAGS = -std=c11 -Wall -g
VALGRIND = valgrind --error-exitcode=1

EULER = euler/main.cpp euler/graph.cpp
LARGE = -v 1000 -e 20000 -s 1
SAMPLE = -v 5 -e 6 -s 33

all: build/euler
	./build/euler $(SAMPLE)

build/euler: $(EULER) euler/graph.hpp | build
	$(CXX) $(CXXFLAGS) $(EULER) -o $@

build/tests: tests/tests.cpp euler/graph.cpp euler/graph.hpp singleton/*.hpp | build
	$(CXX) $(CXXFLAGS) tests/tests.cpp euler/graph.cpp -o $@ -pthread

build/%: bugs/%.c | build
	$(CC) $(CFLAGS) $< -o $@ -pthread

build:
	mkdir -p build

test: build/tests
	./build/tests

# In the next two targets the first program has the bugs, and the second one is fixed

memcheck: build/hello build/hello_fixed
	-valgrind --leak-check=full ./build/hello one two three
	$(VALGRIND) --leak-check=full ./build/hello_fixed one two three

helgrind: build/race build/race_fixed
	-valgrind --tool=helgrind ./build/race
	$(VALGRIND) --tool=helgrind ./build/race_fixed

# Which lines of the graph code do the tests run?
coverage: | build
	$(CXX) $(CXXFLAGS) --coverage tests/tests.cpp euler/graph.cpp -o build/tests_coverage -pthread
	./build/tests_coverage
	gcov -n build/tests_coverage-graph.gcda | grep -A1 "euler/graph.cpp"

# How much time does each function take?
profile: | build
	$(CXX) $(CXXFLAGS) -pg $(EULER) -o build/euler_profile
	cd build && ./euler_profile -v 1000 -e 200000 -s 1 > /dev/null
	gprof -b -p build/euler_profile build/gmon.out | cut -c1-110 | head -15

# How many instructions does each function run?
callgrind: build/euler
	valgrind --tool=callgrind --callgrind-out-file=build/callgrind.out ./build/euler $(LARGE) > /dev/null
	callgrind_annotate build/callgrind.out | cut -c1-140 | head -40

clean:
	rm -rf build

.PHONY: all test memcheck helgrind coverage profile callgrind clean
