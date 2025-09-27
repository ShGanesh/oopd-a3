#ifndef EXCEPTIONS_H_
#define EXCEPTIONS_H_

// The base class for all exceptions in this project
class StudentDBException {
protected:
    const char* message;

public:
    StudentDBException(const char* msg) : message(msg) {}
    // Virtual method to get the error message
    virtual const char* getMessage() const {
        return message;
    }
};


// Thrown when a student is not found in the database
class StudentNotFoundException : public StudentDBException {
public:
    StudentNotFoundException(const char* msg) : StudentDBException(msg) {}
};

// A base class for various invalid input errors
class InvalidInputException : public StudentDBException {
public:
    InvalidInputException(const char* msg) : StudentDBException(msg) {}
};

// Thrown when input is too long for a buffer
class BufferOverflowException : public InvalidInputException {
public:
    BufferOverflowException(const char* msg) : InvalidInputException(msg) {}
};

// Thrown for roll number-related errors
class InvalidRollNumberException : public InvalidInputException {
public:
    InvalidRollNumberException(const char* msg) : InvalidInputException(msg) {}
};

// Thrown for name-related errors
class InvalidNameException : public InvalidInputException {
public:
    InvalidNameException(const char* msg) : InvalidInputException(msg) {}
};

// Thrown when a second name is expected but not found
class NoSecondNameException : public InvalidNameException {
public:
    NoSecondNameException(const char* msg) : InvalidNameException(msg) {}
};

// Thrown when a name contains invalid characters (numbers, symbols)
class InvalidCharInNameException : public InvalidNameException {
public:
    InvalidCharInNameException(const char* msg) : InvalidNameException(msg) {}
};


#endif // EXCEPTIONS_H_