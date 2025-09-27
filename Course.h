#ifndef COURSE_H_
#define COURSE_H_

// Forward declaration of Student class to avoid including the full Student.h.
// Apparantly this is a good practice that can speed up compilation time.
class Student; 

class Course {
private:
    Student** students; // Dynamic array of pointers to Student objects
    int currentSize;
    int capacity;

    // Private helper to expand the array when it gets full
    void resize();

public:
    Course();
    ~Course();

    // Operator to add a student
    void operator+=(Student* newStudent);

    // Operator to find and modify a student by roll number
    Student& operator[](const char* rollNumber);
};

#endif // COURSE_H_