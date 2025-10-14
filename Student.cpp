#include "Student.h"
#include "Exceptions.h"

// Helper Functions for Validation
static void validateName(const SimpleString&  name) {
    const char* nameStr = name.getCStr();
    if (name.getLength() > 50) { // Assuming max name length is 50
        throw BufferOverflowException("Name exceeds maximum length of 50 characters.");
    }
    int spaceIndex = -1;
    for (int i = 0; nameStr[i] != '\0'; i++) {
        if (nameStr[i] == ' ') {
            spaceIndex = i;
            break; // Found the first space
        }
    }

    if (spaceIndex == -1) {
        throw NoSecondNameException("Full name required (must contain a space).");
    }

    // Now, check the "second name" for invalid characters
    for (int i = spaceIndex + 1; nameStr[i] != '\0'; i++) {
        // Allow subsequent spaces (for middle names, etc.)
        if (nameStr[i] == ' ') continue;

        if (!((nameStr[i] >= 'a' && nameStr[i] <= 'z') || (nameStr[i] >= 'A' && nameStr[i] <= 'Z'))) {
            throw InvalidCharInNameException("Second name contains numbers or special characters.");
        }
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
}

// Destructor, also frees new dynamic memory
Student::~Student() {}

const SimpleString& Student::getRollNumber() const {
    return rollNumber;
}

const SimpleString& Student::getName() const {
    return this->name;
}

float Student::getMidSemMarks() const {
    return this->midSemMarks;
}

float Student::getEndSemMarks() const {
    return this->endSemMarks;
}

float Student::getAssignmentMarks() const {
    return this->assignmentMarks;
}

void Student::updateMarks(float mid, float end, float assign) {
    this->midSemMarks = mid;
    this->endSemMarks = end;
    this->assignmentMarks = assign;
}

float Student::getTotalMarks() const {
    return (endSemMarks * 0.6) + (midSemMarks * 0.2) + (assignmentMarks * 0.2);
}


BTechStudent::BTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::BTECH, mid, end, assign) {
    // Base class constructor is sufficient, so this body is empty.
}

MTechStudent::MTechStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::MTECH, mid, end, assign) {
}

PhDStudent::PhDStudent(const SimpleString& roll, const SimpleString& studentName, Branch branch, float mid, float end, float assign)
    : Student(roll, studentName, branch, Level::PHD, mid, end, assign) {
}

/*
In case of different marking schemes, we can override this method in derived classes. For example:
float BTechStudent::getTotalMarks() const {
    return (endSemMarks * 0.5) + (midSemMarks * 0.3) + (assignmentMarks * 0.2);
}
*/
const Level Student::getLevel() const {
    return this->studentLevel;
}

const Branch Student::getBranch() const {
    return this->studentBranch;
}
