#ifndef STUDENT_H_
#define STUDENT_H_

#include "Exceptions.h"
#include "SimpleString.h"

// Enums -> represents student categories in a type-safe way
enum class Level {
    BTECH,
    MTECH,
    PHD
};

enum class Branch {
    CSE,
    ECE
};

// Abstract Base Class Student
class Student {
private: // No one can access without getters/setters
    SimpleString rollNumber;
    SimpleString name;
    Branch studentBranch;
    Level studentLevel;

protected: // Children can access these
    char grade;
    float midSemMarks;
    float endSemMarks;
    float assignmentMarks;

public:
    // Constructor declaration
    Student(const SimpleString& roll, const SimpleString& studentName, Branch branch, Level level, float mid, float end, float assign);

    // Virtual destructor is crucial for a polymorphic base class
    virtual ~Student();

    // Pure virtual function to be implemented by derived classes
    virtual void calculateGrade() = 0;

    // Pure virtual function to get the weighted total marks
    virtual float getTotalMarks() const = 0; 

    // Getter for sorting and printing
    // Getters for sorting and printing
    const SimpleString& getRollNumber() const;
    const SimpleString& getName() const;
    float getMidSemMarks() const;
    float getEndSemMarks() const;
    float getAssignmentMarks() const;

    // A function to modify marks
    void updateMarks(float mid, float end, float assign);
};


class BTechStudent : public Student {
public:
    BTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    void calculateGrade() override;
    float getTotalMarks() const override;
};

class MTechStudent : public Student {
public:
    MTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    void calculateGrade() override;
    float getTotalMarks() const override;
};


class PhDStudent : public Student {
public:
    PhDStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    void calculateGrade() override;
    float getTotalMarks() const override;
};

#endif // STUDENT_H_