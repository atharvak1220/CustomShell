CXX ?= g++
CPPFLAGS ?= -Iinclude -D_POSIX_C_SOURCE=200809L
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic

TARGET := custom-shell
LIB_SOURCES := src/shell.cpp src/parser.cpp src/executor.cpp \
               src/builtins.cpp src/redirection.cpp src/utils.cpp
OBJECTS := $(LIB_SOURCES:.cpp=.o)
TEST_TARGETS := tests/parser_tests tests/builtin_tests tests/execution_tests

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): src/main.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

tests/parser_tests: tests/parser_tests.cpp src/parser.o src/utils.o
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

tests/builtin_tests: tests/builtin_tests.cpp src/builtins.o src/parser.o src/utils.o
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

tests/execution_tests: tests/execution_tests.cpp src/executor.o src/redirection.o \
                       src/parser.o src/utils.o
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

src/%.o: src/%.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGETS)
	./tests/parser_tests
	./tests/builtin_tests
	./tests/execution_tests

clean:
	rm -f $(TARGET) src/*.o $(TEST_TARGETS)
