CXX      := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -Wpedantic -g -O0

TESTS := test_circularqueue test_crc16 test_numtostr test_duration test_stopwatch
BINS  := $(addprefix build/, $(TESTS))

.PHONY: all clean test

all: $(BINS)

build:
	mkdir -p build

build/test_circularqueue: test_circularqueue.cpp test_harness.h | build
	$(CXX) $(CXXFLAGS) -o $@ $<

build/test_crc16: test_crc16.cpp test_harness.h | build
	$(CXX) $(CXXFLAGS) -o $@ $<

build/test_numtostr: test_numtostr.cpp test_harness.h marlin_stubs.h | build
	$(CXX) $(CXXFLAGS) -o $@ $<

build/test_duration: test_duration.cpp test_harness.h marlin_stubs.h | build
	$(CXX) $(CXXFLAGS) -o $@ $<

build/test_stopwatch: test_stopwatch.cpp test_harness.h marlin_stubs.h | build
	$(CXX) $(CXXFLAGS) -o $@ $<

test: $(BINS)
	@status=0; \
	for t in $(BINS); do \
		echo ""; \
		echo ">>> Running $$t ..."; \
		./$$t || status=1; \
	done; \
	exit $$status

clean:
	rm -rf build
