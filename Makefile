CXX := c++
CXXFLAGS := -std=c++17 -Wall -Wextra -I.

TEST_BIN := thread-pool-tests

.PHONY: all test clean

all: $(TEST_BIN)

$(TEST_BIN): thread-pool.cpp thread-pool.hpp tests/thread-pool-tests.cpp
	$(CXX) $(CXXFLAGS) thread-pool.cpp tests/thread-pool-tests.cpp -pthread -o $(TEST_BIN)

test: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -f $(TEST_BIN)
