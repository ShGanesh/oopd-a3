#include "Student.h"
#include "Exceptions.h"

// Helper Functions for Validation
static void validateName(const SimpleString&  name) {
    const char* nameStr = name.getCStr();
    if (name.getLength() > 50) { // Assuming max name length is 50
        throw BufferOverflowException("Name exceeds maximum length of 50 characters.");
    }
    bool hasSpace = false;
    for (int i = 0; nameStr[i] != '\0'; i++) {
        if (nameStr[i] == ' ') {
            hasSpace = true;
        } else if (!((nameStr[i] >= 'a' && nameStr[i] <= 'z') || (nameStr[i] >= 'A' && nameStr[i] <= 'Z'))) {
            throw InvalidCharInNameException("Name contains numbers or special characters.");
        }
    }
    if (!hasSpace) {
        throw NoSecondNameException("Full name required (must contain a space).");
    }
}

static void validateRollNumber(const SimpleString& roll) {
    const char* rollStr = roll.getCStr();
    if (roll.getLength() > 10) { // Assume max roll length is 10
        throw BufferOverflowException("Roll number exceeds maximum length of 10 characters.");
    }
    for (int i = 0; rollStr[i] != '\0'; ++i) {
        bool isDigit = (rollStr[i] >= '0' && rollStr[i] <= '9');
        bool isUpper = (rollStr[i] >= 'A' && rollStr[i] <= 'Z');
        bool isLower = (rollStr[i] >= 'a' && rollStr[i] <= 'z');
        if (!isDigit && !isUpper && !isLower) {
            throw InvalidRollNumberException("Roll number contains invalid symbols or special characters.");
        }
    }
}

// Student Base Class
Student::Student(const SimpleString& roll, const SimpleString& studentName, Branch branch, Level level, float mid, float end, float assign)
    : rollNumber(roll), name(studentName) // Use SimpleString's copy constructor
{
    // 1. Validate inputs
    validateRollNumber(roll);
    validateName(studentName);

    // 2. Assign remaining members
    this->studentBranch = branch;
    this->studentLevel = level;
    this->midSemMarks = mid;
    this->endSemMarks = end;
    this->assignmentMarks = assign;
    this->grade = 'I'; // 'I' for Incomplete, initially
}

// Destructor, also frees new dynamic memory
Student::~Student() {}

const SimpleString& Student::getRollNumber() const {
    return rollNumber;
}

const SimpleString& Student::getName() const {
    return this->name;
}

void Student::updateMarks(float mid, float end, float assign) {
    this->midSemMarks = mid;
    this->endSemMarks = end;
    this->assignmentMarks = assign;
    this->calculateGrade(); // Recalculate grade after updating marks
}


BTechStudent::BTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::BTECH, mid, end, assign) {
    // Base class constructor is sufficient, so this body is empty.
}

void BTechStudent::calculateGrade() { 
    // Grading logic could be different for BTech, MTech and PhDs, so
    // this was implemented separately in each derived class.
    float total = this->getTotalMarks(); // Use the total marks
    if (total >= 90) grade = 'A';
    else if (total >= 80) grade = 'B';
    else if (total >= 70) grade = 'C';
    else if (total >= 60) grade = 'D';
    else grade = 'F';
}
float BTechStudent::getTotalMarks() const {
    return (endSemMarks * 0.6) + (midSemMarks * 0.2) + (assignmentMarks * 0.2);
}


MTechStudent::MTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::MTECH, mid, end, assign) {
}

void MTechStudent::calculateGrade() {
    float total = this->getTotalMarks();
    if (total >= 90) grade = 'A';
    else if (total >= 80) grade = 'B';
    else if (total >= 70) grade = 'C';
    else if (total >= 60) grade = 'D';
    else grade = 'F';
}
float MTechStudent::getTotalMarks() const {
    return (endSemMarks * 0.6) + (midSemMarks * 0.2) + (assignmentMarks * 0.2);
}

PhDStudent::PhDStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::PHD, mid, end, assign) {
}

void PhDStudent::calculateGrade() {
   float total = this->getTotalMarks();
    if (total >= 90) grade = 'A';
    else if (total >= 80) grade = 'B';
    else if (total >= 70) grade = 'C';
    else if (total >= 60) grade = 'D';
    else grade = 'F';
}
float PhDStudent::getTotalMarks() const {
    return (endSemMarks * 0.6) + (midSemMarks * 0.2) + (assignmentMarks * 0.2);
}