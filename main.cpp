#include "Course.h"
#include "Student.h"
#include "Exceptions.h"
#include "SimpleIO.h"

#include <unistd.h> // For open, read, close
#include <fcntl.h>  // For O_RDONLY


// A simple helper to print a title for each test section
void print_test_header(const char* title) {
    SimpleIO::printLine("");
    SimpleIO::printLine("=======================================================");
    SimpleIO::print("    ");
    SimpleIO::printLine(title);
    SimpleIO::printLine("=======================================================");
}

// Helper to convert string to integer
int stringToInt(const char* s) {
    int res = 0;
    while (*s >= '0' && *s <= '9') {
        res = res * 10 + (*s - '0');
        s++;
    }
    return res;
}

// Helper to get the next token from a line buffer, separated by a delimiter
// It modifies the buffer by advancing the pointer `line_ptr`
const char* getToken(const char** line_ptr, char delimiter) {
    const char* line = *line_ptr;
    char* token_buf = nullptr;
    int i = 0;

    // Skip leading delimiters or spaces if any
    while (*line && (*line == delimiter || *line == ' ' || *line == '\r')) {
        line++;  // Skip over delimiters and spaces
    }

    // If line is empty or just delimiters, return nullptr
    if (*line == '\0') {
        *line_ptr = line;  // Update line_ptr to the end
        return nullptr;
    }

    // Allocate memory for token_buf dynamically
    token_buf = new char[128];

    // Copy characters to token buffer until a delimiter or end of string
    while (*line && *line != delimiter && *line != '\n' && *line != '\r' && i < 127) {
        token_buf[i++] = *line++;
    }
    token_buf[i] = '\0';  // Null-terminate the token

    // Update line_ptr to point to the character after the delimiter
    *line_ptr = line;

    return token_buf;
}


// Parses a single line of text and adds the student to the course
void parseAndAddStudent(const char* line, Course& course) {
    if (line == nullptr || *line == '\0') return;

    const char* line_ptr = line;

    // Extract all fields from the comma-separated line
    const char* type_str = getToken(&line_ptr, ',');
    const char* roll_num = getToken(&line_ptr, ',');
    const char* name = getToken(&line_ptr, ',');
    const char* branch_str = getToken(&line_ptr, ',');
    const char* m1_str = getToken(&line_ptr, ',');
    const char* m2_str = getToken(&line_ptr, ',');
    const char* m3_str = getToken(&line_ptr, ',');

    try {
        // Convert strings to required types
        Branch branch;
        SimpleString branch_sstr(branch_str);
        if (branch_sstr == SimpleString("CSE")) {
            branch = Branch::CSE;
        } else if (branch_sstr == SimpleString("ECE")) {
            branch = Branch::ECE;
        } else {
            // Simple error handling for unknown branch
            SimpleIO::printLine(">> Skipped line: Unknown branch specified.");
            return;
        }

        int m1 = stringToInt(m1_str);
        int m2 = stringToInt(m2_str);
        int m3 = stringToInt(m3_str);

        // Create the appropriate student object based on type
        SimpleString type_sstr(type_str);
        if (type_sstr == SimpleString("BTech")) {
            course += new BTechStudent(roll_num, name, branch, m1, m2, m3);
        } else if (type_sstr == "MTech") {
            course += new MTechStudent(roll_num, name, branch, m1, m2, m3);
        } else if (type_sstr == "PhD") {
            course += new PhDStudent(roll_num, name, branch, m1, m2, m3);
        } else {
            // Simple error handling for unknown type
            SimpleIO::printLine(">> Skipped line: Unknown student type specified.");
            return;
        }
        SimpleIO::print(">> Success: Added student ");
        SimpleIO::printLine(name);

    } catch (const StudentDBException& e) {
        // Catch exceptions for this specific student and report, but don't crash
        SimpleIO::print(">> Error processing line for '");
        SimpleIO::print(name);
        SimpleIO::print("': ");
        SimpleIO::printLine(e.getMessage());
    }
}


int main() {
    Course oopdCourse;
    const char* GOODFILE_NAME = "data/students.dat";

    SimpleIO::printLine("\n\nOOPD Assignment 3: Student Database Management System");
    SimpleIO::printLine("We shall be testing a few cases too.");

    // TEST 1: ADDING VALID STUDENT DATA (From GOODFILE)
    print_test_header("TEST 1: Reading Student details from File");
    int fd = open(GOODFILE_NAME, O_RDONLY);
    if (fd < 0) {
        SimpleIO::printLine(">> Error: Could not open the data file 'students.dat'.");
        return 1;
    }

    char buffer[4096];
    int bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    close(fd);

    if (bytes_read < 0) {
        SimpleIO::printLine(">> Error: Could not read from the data file.");
        return 1;
    }
    
    buffer[bytes_read] = '\0'; // Ensure the buffer is a null-terminated string

    // Process the buffer line by line
    char* current_line = buffer;
    while (*current_line) {
        char* next_line = current_line;
        while (*next_line && *next_line != '\n') {
            next_line++;
        }
        
        if (*next_line == '\n') {
            *next_line = '\0'; // Temporarily terminate the current line
            parseAndAddStudent(current_line, oopdCourse);
            current_line = next_line + 1;
        } else {
            // Last line in the file without a trailing newline
            parseAndAddStudent(current_line, oopdCourse);
            break; 
        }
    }


    // --- TEST 2: SORTING AND PRINTING ---
    print_test_header("TEST 2: Printing Initial Unsorted List");
    oopdCourse.printList();

    // TEST 1: ADDING VALID STUDENTS
    print_test_header("TEST 3: Adding More Valid Students through code");
    try {
        oopdCourse += new BTechStudent("BTECH23507", "Pehli Mahila", Branch::CSE, 80, 85, 92);
        oopdCourse += new MTechStudent("MT25005", "Doosri Mahila", Branch::ECE, 87, 95, 98);
        oopdCourse += new PhDStudent("21715", "Teesri Mahila Kaur", Branch::CSE, 76, 78, 89);
        oopdCourse += new BTechStudent("BTECH23111", "Chauthi Mahila", Branch::CSE, 96, 94, 90);
        oopdCourse += new BTechStudent("BTECH23305", "Panchwi Mahila", Branch::ECE, 82, 85, 91);

        SimpleIO::printLine(">> Success: 5 More students added to the course.");
        SimpleIO::printLine(">> Printing Unsorted List.");
        oopdCourse.printList();

    } catch (const StudentDBException& e) {
        SimpleIO::print(">> Unexpected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    print_test_header("TEST 4: Modifying entities through Roll Number");
    try {
        Student& studentToModify = oopdCourse["BTECH23501"];
        studentToModify.updateMarks(80, 90, 100);
        oopdCourse.printOne("BTECH23501");
        SimpleIO::printLine(">> Success: Student record updated.");

    } catch (const StudentNotFoundException& e) {
        SimpleIO::print(">> Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    
    SimpleIO::printLine("\n>> Sorting list by name...");
    oopdCourse.sort(SortCriteria::BY_NAME);
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by roll number...");
    oopdCourse.sort(SortCriteria::BY_ROLL);
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by marks...");
    oopdCourse.sort(SortCriteria::BY_TOTAL_MARKS);
    oopdCourse.printList();

    // --- TEST 5: HANDLING INVALID INPUT EXCEPTIONS ---
    print_test_header("TEST 4: Handling Invalid Inputs");

    // Test 5a: Invalid Character in Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with numbers in name...");
        oopdCourse += new BTechStudent("BTECH23999", "Test Name123", Branch::CSE, 50, 50, 50);
    } catch (const InvalidCharInNameException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }


    // The next few tests hinder the normal program flow too much.
    // You can uncomment and test them.
    /*
    // Test 5b: No Second Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a single name...");
        oopdCourse += new BTechStudent("BTECH23998", "Test", Branch::ECE, 50, 50, 50);
    } catch (const NoSecondNameException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }
    
    // Test 5c: Invalid Roll Number
    try {
        SimpleIO::printLine("\n>> Attempting to add student with invalid roll number...");
        oopdCourse += new BTechStudent("INVALID-ROLL", "Valid Name", Branch::CSE, 50, 50, 50);
    } catch (const InvalidRollNumberException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // Test 5d: Buffer Overflow
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a very long name...");
        oopdCourse += new BTechStudent("BTECH23997", "This Name Is Intentionally Made Very Long To Trigger The Buffer Overflow Exception", Branch::CSE, 50, 50, 50);
    } catch (const BufferOverflowException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }


    // --- TEST 6: HANDLING DATABASE LOGIC EXCEPTIONS ---
    print_test_header("TEST 4: Handling Database Logic Errors");
    try {
        SimpleIO::printLine("\n>> Attempting to find a non-existent student...");
        Student& not_found = oopdCourse["NONEXISTENT001"];
        SimpleIO::printLine(">> Error: Arre student mil gaya!.");
    } catch (const StudentNotFoundException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }
    */
    
    print_test_header("Tests Complete");

    return 0;
}