# Makefile for the Student Database Project

# Compiler and Assembler
CXX = g++
ASM = nasm
ASMFLAGS = -f elf64
CXXFLAGS = -c # -Wall -std=c++11

# Executable name
TARGET = main

# Source files
CPP_SOURCES = main.cpp Student.cpp Course.cpp SimpleString.cpp Trie.cpp SimpleIO.cpp
ASM_SOURCES = syscall.s

# Object files (automatically generated from source files)
OBJECTS = $(CPP_SOURCES:.cpp=.o) $(ASM_SOURCES:.s=.o)

# Default rule: build the executable
all: $(TARGET)

# Rule to link the final executable from all object files
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

# Rule to compile C++ source files into object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

# Rule to assemble assembly files into object files
%.o: %.s
	$(ASM) $(ASMFLAGS) $< -o $@

# Rule to clean up build files
clean:
	rm -f $(OBJECTS) $(TARGET)