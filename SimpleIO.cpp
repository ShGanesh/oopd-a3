#include "SimpleIO.h"
#include "syscall.h" // The header for the assembly functions

// Standard file descriptors
#define STDOUT_FILENO 1

// Helper function: custom strlen, as we can't use libraries
static int my_strlen(const char* s) {
    int len = 0;
    while (s && s[len] != '\0') {
        len++;
    }
    return len;
}

// Main Printing FUnction: All other print functions will call this.
static void sys_write(const char* text) {
    if (!text) return;
    // syscall format: syscall(syscall_number, arg1, arg2, arg3, ...)
    // write syscall: syscall(1, file_descriptor, buffer, count)
    syscall(1, STDOUT_FILENO, text, my_strlen(text));
}


// A simple function to convert a float to a string - only handles 2 decimal places
static void float_to_string(float value, char* buffer) {
    int i = 0;
    
    // Handle negative numbers
    if (value < 0) {
        buffer[i++] = '-';
        value = -value;
    }
    
    // Extract integer part
    int integer_part = (int)value;
    
    // Convert integer part to string (in reverse)
    int temp_int = integer_part;
    int start_int = i;
    if (temp_int == 0) {
        buffer[i++] = '0';
    } else {
        while (temp_int > 0) {
            buffer[i++] = (temp_int % 10) + '0';
            temp_int /= 10;
        }
    }
    int end_int = i - 1;
    
    // Reverse the integer string
    while(start_int < end_int) {
        char temp_char = buffer[start_int];
        buffer[start_int] = buffer[end_int];
        buffer[end_int] = temp_char;
        start_int++;
        end_int--;
    }
    
    // Add decimal point
    buffer[i++] = '.';
    
    // Extract and convert fractional part (2 decimal places)
    float fractional_part = value - integer_part;
    for(int j = 0; j < 2; j++) {
        fractional_part *= 10;
        int digit = (int)fractional_part;
        buffer[i++] = digit + '0';
        fractional_part -= digit;
    }
    
    // Null terminate the string
    buffer[i] = '\0';
}


// Public SimpleIO methods implemented using sys_write
void SimpleIO::print(const char* message) {
    sys_write(message);
}

void SimpleIO::print(const SimpleString& message) {
    sys_write(message.getCStr());
}

void SimpleIO::print(float value) {
    char buffer[32]; // A buffer to hold the resulting string
    float_to_string(value, buffer);
    sys_write(buffer);
}

void SimpleIO::print(const SimpleString& message, int width) {
    sys_write(message.getCStr());
    int padding = width - message.getLength();
    if (padding < 0) padding = 0;
    for (int i = 0; i < padding; ++i) {
        sys_write(" ");
    }
}

void SimpleIO::print(float value, int width) {
    char buffer[32];
    float_to_string(value, buffer); // This helper function is already in your file

    // We need the string's length to calculate padding
    int len = 0;
    while(buffer[len] != '\0') {
        len++;
    }

    sys_write(buffer); // Print the number

    // Now, print the padding
    int padding = width - len;
    if (padding < 0) padding = 0;
    for (int i = 0; i < padding; ++i) {
        sys_write(" ");
    }
}

void SimpleIO::printLine(const char* message) {
    sys_write(message);
    sys_write("\n");
}

void SimpleIO::printLine(const SimpleString& message) {
    sys_write(message.getCStr());
    sys_write("\n");
}

void SimpleIO::printLine(float value) {
    print(value);
    sys_write("\n");
}