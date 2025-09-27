#include "Course.h"
#include "Utils.h"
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
Student& Course::operator[](const char* rollNumber) {
    for (int i = 0; i < currentSize; ++i) {
        // Use our custom strcmp to compare roll numbers
        if (my_strcmp(students[i]->getRollNumber(), rollNumber) == 0) {
            return *students[i];
        }
    }
    // Throw our custom exception class instead of a raw string
    throw StudentNotFoundException("Student with the specified roll number was not found.");
}