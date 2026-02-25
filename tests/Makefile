CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

ROOT := ..
SRC := $(ROOT)/src

TARGET := color_theory_tests
SOURCES := color_theory_tests.cpp $(SRC)/ColorUtil.cpp $(SRC)/ColorWheelSchemes.cpp $(SRC)/ColorWheelScheme.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -I$(SRC) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
