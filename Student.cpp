#include "Student.h"
#include "Utils.h"
#include "Exceptions.h"

// Helper Functions for Validation
static void validateName(const char* name) {
    if (my_strlen(name) > 50) { // Assuming max name length is 50
        throw BufferOverflowException("Name exceeds maximum length of 50 characters.");
    }
    bool hasSpace = false;
    int i = 0;
    while (name[i] != '\0') {
        if (name[i] == ' ') {
            hasSpace = true;
        } else if (!((name[i] >= 'a' && name[i] <= 'z') || (name[i] >= 'A' && name[i] <= 'Z'))) {
            throw InvalidCharInNameException("Name contains numbers or special characters.");
        }
        i++;
    }
    if (!hasSpace) {
        throw NoSecondNameException("Full name required (must contain a space).");
    }
}
static void validateRollNumber(const char* roll) {
    if (my_strlen(roll) > 10) { // Assume max roll length is 10
        throw BufferOverflowException("Roll number exceeds maximum length of 10 characters.");
    }
    for (int i = 0; roll[i] != '\0'; ++i) {
        bool isDigit = (roll[i] >= '0' && roll[i] <= '9');
        bool isUpper = (roll[i] >= 'A' && roll[i] <= 'Z');
        bool isLower = (roll[i] >= 'a' && roll[i] <= 'z');

        // If the character is NOT a digit AND NOT an uppercase letter AND NOT a lowercase letter, it's invalid.
        if (!isDigit && !isUpper && !isLower) {
            throw InvalidRollNumberException("Roll number contains invalid symbols or special characters.");
        }
    }
}

// Student Base Class
Student::Student(const char* roll, const char* studentName, Branch branch, Level level, float mid, float end, float assign) {
    // Validate inputs
    validateRollNumber(roll);
    validateName(studentName);

    // If validation passes, allocate memory and copy
    this->rollNumber = new char[my_strlen(roll) + 1];
    my_strcpy(this->rollNumber, roll);

    this->name = new char[my_strlen(studentName) + 1];
    my_strcpy(this->name, studentName);
    
    this->studentBranch = branch;
    this->studentLevel = level;
    this->midSemMarks = mid;
    this->endSemMarks = end;
    this->assignmentMarks = assign;
    this->grade = 'I'; // 'I' by default
}

// Destructor, also frees new dynamic memory
Student::~Student() {
    delete[] rollNumber;
    delete[] name;
}

const char* Student::getRollNumber() const {
    return rollNumber;
}

void Student::updateMarks(float mid, float end, float assign) {
    this->midSemMarks = mid;
    this->endSemMarks = end;
    this->assignmentMarks = assign;
    this->calculateGrade(); // Recalculate grade after updating marks
}


BTechStudent::BTechStudent(const char* roll, const char* studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::BTECH, mid, end, assign) {
    // Base class constructor is sufficient, so this body is empty.
}

void BTechStudent::calculateGrade() {
    // Grading logic could be different for BTech, MTech and PhDs, so
    // This was implemented separately in each derived class.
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


MTechStudent::MTechStudent(const char* roll, const char* studentName, Branch branch, float mid, float end, float assign)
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

PhDStudent::PhDStudent(const char* roll, const char* studentName, Branch branch, float mid, float end, float assign)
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