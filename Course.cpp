#include "Course.h"
#include "SimpleIO.h"
#include "Trie.h"
#include "Exceptions.h"
#include "Student.h"

// Constructor
Course::Course() {
    capacity = 10; // Initial capacity
    currentSize = 0;
    students = new Student*[capacity];
}

// Destructor to clean up all dynamically allocated students
Course::~Course() {
    for (int i = 0; i < currentSize; ++i) {
        delete students[i]; // Free each Student object
    }
    delete[] students; // Free the array of pointers
}

// Private helper to expand the array when it gets full
void Course::resize() {
    capacity *= 2;
    Student** newStudents = new Student*[capacity];
    for (int i = 0; i < currentSize; ++i) {
        newStudents[i] = students[i];
    }
    delete[] students;
    students = newStudents;
}

// Operator to add a student
void Course::operator+=(Student* newStudent) {
    if (currentSize == capacity) {
        resize();
    }
    students[currentSize++] = newStudent;
}

// Operator to find and modify a student by roll number
Student& Course::operator[](const SimpleString& rollNumber) {
    for (int i = 0; i < currentSize; ++i) {
        // Use our custom strcmp to compare roll numbers
        if (students[i]->getRollNumber() == rollNumber) {
            return *students[i];
        }
    }
    throw StudentNotFoundException("Student with the specified roll number was not found.");
}

// Public sort method that calls the appropriate helper
void Course::sort(SortCriteria criteria) {
    if (currentSize <= 1) return; // No need to sort

    switch (criteria) {
        case SortCriteria::BY_NAME:
            sortByName();
            break;
        case SortCriteria::BY_ROLL:
            sortByRollNumber();
            break;
        case SortCriteria::BY_TOTAL_MARKS:
            sortByTotalMarks();
            break;
    }
}

// 1. Sort by name using the Trie
void Course::sortByName() {
    Trie nameTrie;
    for (int i = 0; i < currentSize; ++i) {
        nameTrie.insert(students[i]->getName(), students[i]);
    }
    // The trie traversal will give us the students in alphabetical order
    nameTrie.getSortedStudents(this->students);
}

// 2. Sort by roll number (using Bubble Sort for simplicity lol)
void Course::sortByRollNumber() {
    for (int i = 0; i < currentSize - 1; i++) {
        for (int j = 0; j < currentSize - i - 1; j++) {
            if (students[j]->getRollNumber() > students[j + 1]->getRollNumber()) {
                Student* temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}

// 3. Sort by total marks (descending, using Bubble Sort)
void Course::sortByTotalMarks() {
    for (int i = 0; i < currentSize - 1; i++) {
        for (int j = 0; j < currentSize - i - 1; j++) {
            if (students[j]->getTotalMarks() < students[j + 1]->getTotalMarks()) {
                Student* temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
}


// Printing in a Tabular FOrmat
void Course::printList() const {
    SimpleIO::printLine("-------------------------------------------------------------------");
    SimpleIO::print("Roll Number", 20);
    SimpleIO::print("Name", 25);
    SimpleIO::printLine("Total Marks (Weighted)");
    SimpleIO::printLine("-------------------------------------------------------------------");

    for (int i = 0; i < currentSize; ++i) {
        SimpleIO::print(students[i]->getRollNumber(), 20);
        SimpleIO::print(students[i]->getName(), 25);
        SimpleIO::printLine(students[i]->getTotalMarks());
    }
    SimpleIO::printLine("-------------------------------------------------------------------");
}

// Printing Single entity
void Course::printOne(const SimpleString& rollNumber) const {
    SimpleIO::printLine("-------------------------------------------------------------------");
    SimpleIO::print("Roll Number", 20);
    SimpleIO::print("Name", 20);
    SimpleIO::printLine("Total Marks (Weighted)");
    SimpleIO::printLine("-------------------------------------------------------------------");

    for (int i = 0; i < currentSize; ++i) {
        if (students[i]->getRollNumber() == rollNumber){
            SimpleIO::print(students[i]->getRollNumber(), 20);
            SimpleIO::print(students[i]->getName(), 20);
            SimpleIO::printLine(students[i]->getTotalMarks());
        }
    }
    SimpleIO::printLine("-------------------------------------------------------------------");
}


int Course::getSize() const {
    return currentSize;
}
