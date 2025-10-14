# Student Management System in C++

## Description

This is for Assignment 3 of OOPD (IIITD-Monsoon '25 Semester).

It handles students from different levels (BTech, MTech, PhD) and branches (CSE, ECE). The system is designed to add and modify student records, handle data entry errors gracefully, and sort the data based on multiple criteria.

The program is built without using any C++ standard libraries like `<string>` or `<vector>`, relying instead on custom classes for string handling and data storage to demonstrate core OOP principles.

## Project Structure

```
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
```

## Fulfillment of Assignment Requirements

**Class Structure and Polymorphism:** A polymorphic relationship was established with an abstract base class Student and derived classes BTechStudent, MTechStudent, and PhDStudent. This allows for treating all student types uniformly within the Course class. The Student class features a virtual destructor to ensure proper cleanup of derived class objects.
Files: `Student.h`, `Student.cpp`

**Data Abstraction and Hiding:** All student data members are kept private or protected within the Student class, with access provided through public getter methods. This enforces the principles of data hiding and abstraction.
Files: `Student.h`

**Operator Overloading:** To add a new student, the `+=` operator is overloaded in the Course class
$$void operator+=(Student* newStudent)$$

To find and modify a student record by their roll number, the subscript `[]` operator is overloaded,
$$\text{Student}\& \text{ operator}[]( \text{const SimpleString}\& \text{rollNumber})$$
Which returns a reference to the student object.
Files: `Course.h`, `Course.cpp`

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

The output will be saved as `NEW_FILE.dat` in the `/data` folder.

## How to Clean

To remove the compiled object files and the executable, run:
> $ make clean
