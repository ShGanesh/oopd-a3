#ifndef SIMPLESTRING_H_
#define SIMPLESTRING_H_

class SimpleString {
private:
    char* str;
    int length;

public:
    // Constructors and Destructor
    SimpleString();
    SimpleString(const char* s);
    SimpleString(const SimpleString& other);
    ~SimpleString();

    // Operators
    SimpleString& operator=(const SimpleString& other);
    bool operator==(const SimpleString& other) const;
    bool operator<(const SimpleString& other) const;
    bool operator>(const SimpleString& other) const;

    // Public methods
    int getLength() const;
    const char* getCStr() const;
};

#endif // SIMPLESTRING_H_