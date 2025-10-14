#ifndef STUDENT_H_
#define STUDENT_H_

#include "Exceptions.h"
#include "SimpleString.h"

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

    // To get the weighted total marks
    float getTotalMarks() const; 

    // Getters for sorting and printing
    const SimpleString& getRollNumber() const;
    const SimpleString& getName() const;
    float getMidSemMarks() const;
    float getEndSemMarks() const;
    float getAssignmentMarks() const;
    const Level getLevel() const;
    const Branch getBranch() const;

    // A function to modify marks
    void updateMarks(float mid, float end, float assign);
};

// Assuming fixed weightages for simplicity. If those are different, we can modify the derived classes accordingly.
class BTechStudent : public Student {
public:
    BTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    // float getTotalMarks() const override;
};

class MTechStudent : public Student {
public:
    MTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    // float getTotalMarks() const override;
};

class PhDStudent : public Student {
public:
    PhDStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign);
    // float getTotalMarks() const override;
};

#endif // STUDENT_H_