#include "Course.h"
#include "Student.h"
#include "Exceptions.h"
#include "SimpleIO.h"

// A simple helper to print a title for each test section
void print_test_header(const char* title) {
    SimpleIO::printLine("");
    SimpleIO::printLine("=============================================");
    SimpleIO::print("    ");
    SimpleIO::printLine(title);
    SimpleIO::printLine("=============================================");
}

int main() {
    Course oopdCourse;

    SimpleIO::printLine("OOPD Assignment 3: Student Database Management System");
    SimpleIO::printLine("We shall be testing a few cases too.");

    // --- TEST 1: ADDING VALID STUDENTS ---
    print_test_header("TEST 1: Adding Valid Students");
    try {
        oopdCourse += new BTechStudent("BTECH23501", "Pehla Insaan", Branch::CSE, 75, 85, 95);
        oopdCourse += new MTechStudent("MT25004", "Doosra Insaan", Branch::ECE, 80, 90, 100);
        oopdCourse += new PhDStudent("21705", "Teesra Insaan Mehta", Branch::CSE, 88, 78, 98);
        oopdCourse += new BTechStudent("BTECH23101", "Chautha Insaan", Branch::CSE, 95, 92, 88);
        oopdCourse += new BTechStudent("BTECH23205", "Panchwa Insaan", Branch::ECE, 65, 72, 78);

        SimpleIO::printLine(">> Success: 5 students added to the course.");
    } catch (const StudentDBException& e) {
        SimpleIO::print(">> Unexpected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // --- TEST 2: SORTING AND PRINTING ---
    print_test_header("TEST 2: Initial Unsorted List");
    oopdCourse.printList();
    
    SimpleIO::printLine("\n>> Sorting list by name...");
    oopdCourse.sort(SortCriteria::BY_NAME);
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by roll number...");
    oopdCourse.sort(SortCriteria::BY_ROLL);
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by marks...");
    oopdCourse.sort(SortCriteria::BY_TOTAL_MARKS);
    oopdCourse.printList();

    // --- TEST 3: HANDLING INVALID INPUT EXCEPTIONS ---
    print_test_header("TEST 3: Handling Invalid Inputs");

    // Test 3a: Invalid Character in Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with numbers in name...");
        oopdCourse += new BTechStudent("BTECH23999", "Test Name123", Branch::CSE, 50, 50, 50);
    } catch (const InvalidCharInNameException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

 /*
    // The next few tests hinder the normal program flow too much.
    // You can uncomment and test them.

    // Test 3b: No Second Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a single name...");
        oopdCourse += new BTechStudent("BTECH23998", "Test", Branch::ECE, 50, 50, 50);
    } catch (const NoSecondNameException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }
    
    // Test 3c: Invalid Roll Number
    try {
        SimpleIO::printLine("\n>> Attempting to add student with invalid roll number...");
        oopdCourse += new BTechStudent("INVALID-ROLL", "Valid Name", Branch::CSE, 50, 50, 50);
    } catch (const InvalidRollNumberException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // Test 3d: Buffer Overflow
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a very long name...");
        oopdCourse += new BTechStudent("BTECH23997", "This Name Is Intentionally Made Very Long To Trigger The Buffer Overflow Exception", Branch::CSE, 50, 50, 50);
    } catch (const BufferOverflowException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }


    // --- TEST 4: HANDLING DATABASE LOGIC EXCEPTIONS ---
    print_test_header("TEST 4: Handling Database Logic Errors");
    try {
        SimpleIO::printLine("\n>> Attempting to find a non-existent student...");
        Student& not_found = oopdCourse["NONEXISTENT001"];
        // This next line should not be reached
        SimpleIO::printLine(">> Error: Arre student mil gaya!.");
    } catch (const StudentNotFoundException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }
    */
    
    print_test_header("Tests Complete");

    return 0;
}