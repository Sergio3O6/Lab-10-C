# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++11

# Target executable name
TARGET = lab10

# Default rule: build the program
all: $(TARGET)

# How to build the target
$(TARGET): main.o
	$(CXX) $(CXXFLAGS) -o $(TARGET) main.o

# How to build object file from source
main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

# Clean up compiled files
clean:
	rm -f *.o $(TARGET)
