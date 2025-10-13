# Student Management System in C++

## Description            
This is for Assignment 3 of OOPD (IIITD-Monsoon '25 Semester).          
It handles students from different levels (BTech, MTech, PhD) and branches (CSE, ECE). The system is designed to add and modify student records, handle data entry errors gracefully, and sort the data based on multiple criteria.
The program is built without using any C++ standard libraries like `<string>` or `<vector>`, relying instead on custom classes for string handling and data storage to demonstrate core OOP principles.

## Project Structure

.
├── Makefile
├── README.md
├── data/
│   └── students.dat
├── Course.h / Course.cpp
├── Exceptions.h
├── SimpleIO.h / SimpleIO.cpp
├── SimpleString.h / SimpleString.cpp
├── Student.h / Student.cpp
├── Trie.h / Trie.cpp
├── main.cpp
└── syscall.h/.s             

### Sample Output Format

    OOPD Assignment 3: Student Database Management System
    We shall be testing a few cases too.

    =============================================
        TEST 1: Reading Student details from File
    =============================================
    >> Success: Added student Pehla Insaan
    >> Success: Added student Doosra Insaan
    >> Success: Added student Teesra Insaan Mehta
    >> Success: Added student Chautha Insaan
    >> Success: Added student Panchwa Insaan
    
    =============================================
        TEST 2: Initial Unsorted List
    =============================================
    -------------------------------------------------
    Roll Number         Name                Total Marks
    -------------------------------------------------
    BTECH23501          Pehla Insaan        85.00
    MT25004             Doosra Insaan       90.00
    21705               Teesra Insaan Mehta 84.00
    BTECH23101          Chautha Insaan      91.80
    BTECH23205          Panchwa Insaan      71.80
    -------------------------------------------------
    
    >> Sorting list by name...
    -------------------------------------------------
    Roll Number         Name                Total Marks
    -------------------------------------------------
    BTECH23101          Chautha Insaan      91.80
    MT25004             Doosra Insaan       90.00
    BTECH23205          Panchwa Insaan      71.80
    BTECH23501          Pehla Insaan        85.00
    21705               Teesra Insaan Mehta 84.00
    -------------------------------------------------
    
    >> Sorting list by roll number...
    -------------------------------------------------
    Roll Number         Name                Total Marks
    -------------------------------------------------
    21705               Teesra Insaan Mehta 84.00
    BTECH23101          Chautha Insaan      91.80
    BTECH23205          Panchwa Insaan      71.80
    BTECH23501          Pehla Insaan        85.00
    MT25004             Doosra Insaan       90.00
    -------------------------------------------------
    
    >> Sorting list by marks...
    -------------------------------------------------
    Roll Number         Name                Total Marks
    -------------------------------------------------
    BTECH23101          Chautha Insaan      91.80
    MT25004             Doosra Insaan       90.00
    BTECH23501          Pehla Insaan        85.00
    21705               Teesra Insaan Mehta 84.00
    BTECH23205          Panchwa Insaan      71.80
    -------------------------------------------------
    
    =============================================
        TEST 3: Handling Invalid Inputs
    =============================================
    
    >> Attempting to add student with numbers in name...
    >> Caught Expected Error: Name contains numbers or special characters.
    
    =============================================
        Tests Complete
    =============================================

## Development Process
The project was developed in three main phases:

Phase 1. Foundation: I first created the core class structures necessary. Concurrently, I designed the exception classes to ensure a robust error-handling mechanism was in place from the start. The function to compute total marks for each student was also implemented in this phase.

Phase 2: Core Functionality and Utilities: With the base structure in place, I moved on to implementing the main features. This involved adding the required sorting functions, including the specialized Trie-based sort for names. To satisfy the "no standard libraries" constraint, I developed the SimpleString and SimpleIO utility classes from scratch, which was a critical and challenging part of this phase.

Phase 3: Integration and I/O: The final phase involved integrating all components and adding the data input functionality. I implemented the logic to read from a comma-separated .dat file, parse each line, and create the appropriate student objects to populate the Course roster.


## How to Build

To compile the program, navigate to the source code directory in your terminal and run the `make` command:

> $ make

This will use the provided `Makefile` to compile all source files.
* Creates an executable named `main` in the current directory.

## How to Run

Run the program from the terminal, using 
> $ ./main

## How to Clean

To remove the compiled object files and the executable, run:
> $ make clean

