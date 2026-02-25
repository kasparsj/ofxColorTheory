CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic

ROOT := ../..
SRC := $(ROOT)/src

TARGET := cpp_only_example
SOURCES := main.cpp $(SRC)/ColorUtil.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -I$(SRC) $(SOURCES) -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
