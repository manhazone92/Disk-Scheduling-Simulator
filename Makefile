CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Iinclude
TARGET = simulator
SOURCES = src/main.cpp src/algorithms.cpp

.PHONY: all clean test
all: $(TARGET)

$(TARGET): $(SOURCES) include/algorithms.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

test:
	$(CXX) $(CXXFLAGS) tests/test_algorithms.cpp src/algorithms.cpp -o test_runner
	./test_runner

clean:
	rm -f $(TARGET) test_runner
