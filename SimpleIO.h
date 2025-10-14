#ifndef SIMPLEIO_H_
#define SIMPLEIO_H_

#include "SimpleString.h"

// A static class for basic console I/O operations
class SimpleIO {
public:
    // Print without a newline
    static void print(const char* message);
    static void print(const SimpleString& message);
    static void print(float value);

    // Print with padding
    static void print(const SimpleString& message, int width);
    static void print(float value, int width); // <-- ADD THIS LINE


    // Print with a newline
    static void printLine(const char* message);
    static void printLine(const SimpleString& message);
    static void printLine(float value);
};

#endif // SIMPLEIO_H_