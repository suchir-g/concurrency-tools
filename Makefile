CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude

TEST_BIN := build/thread_pool_tests

.PHONY: all test clean build

all: $(TEST_BIN)

build:
	mkdir -p build

$(TEST_BIN): src/thread_pool.cpp include/concurrency_tools/thread_pool.hpp tests/thread_pool_tests.cpp | build
	$(CXX) $(CXXFLAGS) src/thread_pool.cpp tests/thread_pool_tests.cpp -pthread -o $(TEST_BIN)

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(TEST_BIN)
