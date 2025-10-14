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

// Helper to get the next token from a line buffer, separated by a delimiter.
// It takes a buffer from the caller to prevent memory leaks.
void getToken(const char** line_ptr, char delimiter, char* token_buf, int buf_size) {
    const char* line = *line_ptr;
    int i = 0;

    // Skip leading delimiters or spaces if any
    while (*line && (*line == delimiter || *line == ' ' || *line == '\r')) {
        line++;
    }

    // If line is empty or just delimiters, clear the buffer and return
    if (*line == '\0') {
        *line_ptr = line;
        if (buf_size > 0) token_buf[0] = '\0';
        return;
    }

    // Copy characters to token buffer until a delimiter or end of string
    while (*line && *line != delimiter && *line != '\n' && *line != '\r' && i < buf_size - 1) {
        token_buf[i++] = *line++;
    }
    token_buf[i] = '\0'; // Null-terminate the token

    // Update line_ptr to point to the character after the token
    *line_ptr = line;
}


// Parses a single line of text and adds the student to the course
// This function uses stack-allocated buffers for tokens.
void parseAndAddStudent(const char* line, Course& course) {
    if (line == nullptr || *line == '\0') return;

    const char* line_ptr = line;

    // Buffers to hold the tokens from the line
    char type_str[32], roll_num[32], name[64], branch_str[16];
    char m1_str[8], m2_str[8], m3_str[8];

    // Extract all fields from the comma-separated line
    getToken(&line_ptr, ',', type_str, sizeof(type_str));
    getToken(&line_ptr, ',', roll_num, sizeof(roll_num));
    getToken(&line_ptr, ',', name, sizeof(name));
    getToken(&line_ptr, ',', branch_str, sizeof(branch_str));
    getToken(&line_ptr, ',', m1_str, sizeof(m1_str));
    getToken(&line_ptr, ',', m2_str, sizeof(m2_str));
    getToken(&line_ptr, ',', m3_str, sizeof(m3_str));

    // Check if essential fields were read
    if (type_str[0] == '\0' || roll_num[0] == '\0' || name[0] == '\0') {
        return; // Skip empty or malformed lines
    }

    try {
        // Convert strings to required types
        Branch branch;
        SimpleString branch_sstr(branch_str);
        if (branch_sstr == SimpleString("CSE")) {
            branch = Branch::CSE;
        } else if (branch_sstr == SimpleString("ECE")) {
            branch = Branch::ECE;
        } else {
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
            SimpleIO::printLine(">> Skipped line: Unknown student type specified.");
            return; 
        }
        SimpleIO::print(">> Success: Added student ");
        SimpleIO::printLine(name);

    } catch (const StudentDBException& e) {
        SimpleIO::print(">> Error processing line for '");
        SimpleIO::print(name);
        SimpleIO::print("': ");
        SimpleIO::printLine(e.getMessage());
    }
}

// Helper to convert an integer to a string
void intToString(int value, char* buffer) {
    int i = 0;
    if (value == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return;
    }
    int start = i;
    while (value > 0) {
        buffer[i++] = (value % 10) + '0';
        value /= 10;
    }
    buffer[i] = '\0';
    int end = i - 1;
    while (start < end) {
        char temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }
}


// Helper to convert Level enum to string
const char* levelToString(Level level) {
    switch (level) {
        case Level::BTECH: return "BTech";
        case Level::MTECH: return "MTech";
        case Level::PHD:   return "PhD";
        default:           return "Unknown";
    }
}

// Helper to convert Branch enum to string
const char* branchToString(Branch branch) {
    switch (branch) {
        case Branch::CSE: return "CSE";
        case Branch::ECE: return "ECE";
        default:          return "Unknown";
    }
}

// Saves the current student list to the specified file
void saveToFile(const Course& course, const char* filename) {
    // Open the file for writing. Create it if it doesn't exist. Truncate it if it does.
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        SimpleIO::printLine(">> Error: Could not open file for saving.");
        return;
    }

    for (int i = 0; i < course.getSize(); ++i) {
        Student& student = course.getStudent(i); 
        char lineBuffer[256]; // A buffer to build a line
        char m1_str[10], m2_str[10], m3_str[10];

        // Convert marks to strings
        intToString((int)student.getMidSemMarks(), m1_str);
        intToString((int)student.getEndSemMarks(), m2_str);
        intToString((int)student.getAssignmentMarks(), m3_str);

        // Just manually concatenated the Comma-Separated Line here
          char* current = lineBuffer;
          const char* level = levelToString(student.getLevel());
        while (*level) *current++ = *level++;
          *current++ = ',';
          const char* roll = student.getRollNumber().getCStr();
        while (*roll) *current++ = *roll++;
          *current++ = ',';
          const char* name = student.getName().getCStr();
        while (*name) *current++ = *name++;
          *current++ = ',';
         const char* branch = branchToString(student.getBranch());
        while (*branch) *current++ = *branch++;
          *current++ = ',';
          char* m1 = m1_str;
        while (*m1) *current++ = *m1++;
          *current++ = ',';
          char* m2 = m2_str;
        while (*m2) *current++ = *m2++;
         *current++ = ',';
          char* m3 = m3_str;
        while (*m3) *current++ = *m3++;
          *current++ = '\n';
          *current = '\0';

        // Write the line to the file
        write(fd, lineBuffer, current - lineBuffer);
    }

    close(fd);
}


int main() {
    Course oopdCourse;
    const char* GOODFILE_NAME = "data/students.dat";

    SimpleIO::printLine("\n\nOOPD Assignment 3: Student Database Management System");
    SimpleIO::printLine("We shall be testing a few cases too.");

    // TEST 1: ADDING VALID STUDENT DATA (From input file)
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


    // TEST 2: PRINTING
    print_test_header("TEST 2: Printing Initial Unsorted List");
    oopdCourse.printList();

    // TEST 3: ADDING VALID STUDENTS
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

    // TEST 4: UPDATING STUDENT MARKS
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

    // TEST 5: SORTINGs
    print_test_header("TEST 5: SORTING- In Different Ways:");
    SimpleIO::printLine("\n>> Sorting list by name...");
    oopdCourse.sort(SortCriteria::BY_NAME);
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by roll number...");
    oopdCourse.sort(SortCriteria::BY_ROLL);
    oopdCourse.printList();
    
    SimpleIO::printLine("\n>> Sorting list by MidSem marks...");
    oopdCourse.sort(SortCriteria::BY_MIDSEM_MARKS); // Can also sort by other criteria like BY_ENDSEM_MARKS, BY_ASSIGNMENT_MARKS
    oopdCourse.printList();

    SimpleIO::printLine("\n>> Sorting list by total marks...");
    oopdCourse.sort(SortCriteria::BY_TOTAL_MARKS);
    oopdCourse.printList();

    // --- TEST 6: HANDLING INVALID INPUT EXCEPTIONS ---
    print_test_header("TEST 6: Handling Invalid Inputs");

    // Test 6a: Invalid Character in Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with numbers in name...");
        oopdCourse += new BTechStudent("BTECH23999", "Test Name123", Branch::CSE, 50, 50, 50);
    } catch (const InvalidCharInNameException& e) {
        SimpleIO::print(">> ! Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // Test 6b: No Second Name
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a single name...");
        oopdCourse += new BTechStudent("BTECH23998", "Test", Branch::ECE, 50, 50, 50);
    } catch (const NoSecondNameException& e) {
        SimpleIO::print(">> ! Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }
    
    // Test 6c: Invalid Roll Number
    try {
        SimpleIO::printLine("\n>> Attempting to add student with invalid roll number...");
        oopdCourse += new BTechStudent("INVALID-ROLL", "Valid Name", Branch::CSE, 50, 50, 50);
    } catch (const StudentDBException& e) {
        SimpleIO::print(">> ! Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // Test 6d: Buffer Overflow
    try {
        SimpleIO::printLine("\n>> Attempting to add student with a very long name...");
        oopdCourse += new BTechStudent("BTECH23997", "This Name Is Intentionally Made Very Long To Trigger The Buffer Overflow Exception", Branch::CSE, 50, 50, 50);
    } catch (const BufferOverflowException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    // --- TEST 7: HANDLING DATABASE LOGIC EXCEPTIONS ---
    print_test_header("TEST 7: Handling Database Logic Errors");
    try {
        SimpleIO::printLine("\n>> Attempting to find a non-existent student...");
        Student& not_found = oopdCourse["NONEXISTENT001"];
        SimpleIO::printLine(">> Error: Arre student mil gaya? Trahimaam Trahimaam Trahimaam.");
    } catch (const StudentNotFoundException& e) {
        SimpleIO::print(">> Caught Expected Error: ");
        SimpleIO::printLine(e.getMessage());
    }

    
    print_test_header("Tests Complete");

    print_test_header("FINAL STEP: Saving all changes to data/NEW_FILE.dat");
    saveToFile(oopdCourse, "./data/NEW_FILE.dat");
    SimpleIO::printLine(">> Data successfully saved.");


    return 0;
}