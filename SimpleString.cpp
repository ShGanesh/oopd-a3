#include "SimpleString.h"

// Helper: string length for null-terminated C-style string
static int my_strlen(const char* s) {
    int len = 0;
    while (s && s[len] != '\0') {
        len++;
    }
    return len;
}

// Helper: string copy
static void my_strcpy(char* dest, const char* src) {
    int i = 0;
    while (src && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Helper: string comparision (Essentially character comparision for EVERYTHING)
static int my_strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

// Initializes an empty string
SimpleString::SimpleString() {
    length = 0;
    str = new char[1];
    str[0] = '\0';
}

// Constructor from C-style string
SimpleString::SimpleString(const char* s) {
    length = my_strlen(s);
    str = new char[length + 1];
    my_strcpy(str, s);
}

// Copy Constructor
SimpleString::SimpleString(const SimpleString& other) {
    length = other.length;
    str = new char[length + 1];
    my_strcpy(str, other.str);
}

// Destructor
SimpleString::~SimpleString() {
    delete[] str;
}

// Copy assignment (=) operator
// Does proper memory management and self-assignment check
SimpleString& SimpleString::operator=(const SimpleString& other) {
    if (this == &other) {
        return *this;
    }
    delete[] str;
    length = other.length;
    str = new char[length + 1];
    my_strcpy(str, other.str);
    return *this;
}

// Operator returns True if strings are equal
bool SimpleString::operator==(const SimpleString& other) const {
    return my_strcmp(this->str, other.str) == 0;
}

// Less-than
bool SimpleString::operator<(const SimpleString& other) const {
    return my_strcmp(this->str, other.str) < 0;
}

// Greater-than
bool SimpleString::operator>(const SimpleString& other) const {
    return my_strcmp(this->str, other.str) > 0;
}

int SimpleString::getLength() const {
    return length;
}

// Returns a pointer to the underlying C-style string
const char* SimpleString::getCStr() const {
    return str;
}