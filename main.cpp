#include <iostream> // NOTE: For testing purposes ONLY. Replace with SimpleIO later.
#include "Course.h"
#include "Student.h"
#include "Exceptions.h"
#include "Utils.h"

// A simple function to print student details for the test
void printStudentInfo(Student& s) {
    std::cout << "  Roll No: " << s.getRollNumber() << ", Total Marks: " << s.getTotalMarks() << std::endl;
}

int main() {
    std::cout << "--- Student Database Test ---" << std::endl;

    Course oopdCourse;

    try {
        // TEST 1: Add valid students
        std::cout << "\n[TEST 1] Adding valid students..." << std::endl;
        oopdCourse += new BTechStudent("BTECH23501", "Raj Kumar", Branch::CSE, 75, 85, 95);
        oopdCourse += new MTechStudent("MT25004", "Priya Sharma", Branch::ECE, 80, 90, 100);
        oopdCourse += new PhDStudent("21705", "Anil Mehta", Branch::CSE, 88, 78, 98);
        std::cout << "  Successfully added 3 students." << std::endl;

        // TEST 2: Retrieve and display data
        std::cout << "\n[TEST 2] Retrieving student MT25004..." << std::endl;
        Student& priya = oopdCourse["MT25004"];
        printStudentInfo(priya);

        // TEST 3: Modify student data
        std::cout << "\n[TEST 3] Updating marks for student MT25004..." << std::endl;
        priya.updateMarks(100, 100, 100);
        std::cout << "  Marks updated. New details:" << std::endl;
        printStudentInfo(priya);

        // TEST 4: Attempt to create an invalid student
        std::cout << "\n[TEST 4] Attempting to add a student with an invalid name..." << std::endl;
        try {
            oopdCourse += new BTechStudent("23502", "InvalidName123", Branch::ECE, 50, 50, 50);
        } catch (const InvalidInputException& e) {
            std::cout << "  Caught expected error: " << e.getMessage() << std::endl;
        }

        // TEST 5: Attempt to find a non-existent student
        std::cout << "\n[TEST 5] Attempting to find non-existent student 99999..." << std::endl;
        Student& nonExistent = oopdCourse["99999"]; // This line will throw

    } catch (const StudentDBException& e) {
        // This will catch the error from TEST 5 or any other unexpected DB errors
        std::cout << "  Caught a database exception: " << e.getMessage() << std::endl;
    }

    std::cout << "\n--- Testing Complete ---" << std::endl;

    return 0;
}
