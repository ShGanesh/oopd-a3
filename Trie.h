#ifndef TRIE_H_
#define TRIE_H_

#include "Student.h" // We need the Student definition
#include "SimpleString.h"

const int ALPHABET_SIZE = 52; // 26 lowercase + 26 uppercase

class TrieNode {
public:
    TrieNode* children[ALPHABET_SIZE];
    Student* studentPtr; // Pointer to the student if this node ends a name

    TrieNode();
    ~TrieNode();
};

class Trie {
private:
    TrieNode* root;
    // Helper function to map char to an index (0-51)
    int charToIndex(char c);
    // Recursive helper for traversal
    void collect(TrieNode* node, Student** studentList, int& index);

public:
    Trie();
    ~Trie();
    void insert(const SimpleString& name, Student* student);
    void getSortedStudents(Student** studentList);
};

#endif // TRIE_H_