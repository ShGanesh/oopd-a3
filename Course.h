#ifndef COURSE_H_
#define COURSE_H_

#include "SimpleString.h"
// Forward declaration of Student class to avoid including the full Student.h.
// Apparantly this is a good practice that can speed up compilation time.
class Student; 

// Enum to specify how to sort the student list
enum class SortCriteria {
    BY_NAME,
    BY_ROLL,
    BY_TOTAL_MARKS,
    BY_MIDSEM_MARKS,
    BY_ENDSEM_MARKS,
    BY_ASSIGNMENT_MARKS
};


class Course {
private:
    Student** students; // Dynamic array of pointers to Student objects
    int currentSize;
    int capacity;

    // Private helper to expand the array when it gets full
    void resize();

    // Private sorting helpers
    void sortByName();
    void sortByRollNumber();
    void sortByTotalMarks();
    void sortByMidSemMarks();
    void sortByEndSemMarks();
    void sortByAssignmentMarks();

public:
    Course();
    ~Course();

    // Operator to add a student
    void operator+=(Student* newStudent);

    // Operator to find and modify a student by roll number
    Student& operator[](const SimpleString& rollNumber);
    Student& getStudent(int index) const;


    void sort(SortCriteria criteria);
    void printList() const;
    void printOne(const SimpleString& rollNumber) const;
    int getSize() const;

};

#endif // COURSE_H_