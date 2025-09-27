#include "Trie.h"
#include "SimpleString.h"

// TrieNode Constructor & Destructor
TrieNode::TrieNode() {
    studentPtr = nullptr;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        children[i] = nullptr;
    }
}

TrieNode::~TrieNode() {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        delete children[i]; // This will recursively delete nodes
    }
}

// Trie Implementation
int Trie::charToIndex(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - 'a';
    } else if (c >= 'A' && c <= 'Z') {
        return (c - 'A') + 26;
    }
    return -1; // Invalid character
}

Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    delete root;
}

void Trie::insert(const SimpleString& name, Student* student) {
    TrieNode* current = root;
    const char* nameStr = name.getCStr();
    for (int i = 0; nameStr[i] != '\0'; i++) {
        // We only consider alphabetic characters for the trie structure
        int index = charToIndex(nameStr[i]);
        if (index != -1) {
            if (!current->children[index]) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
    }
    current->studentPtr = student; // Mark end of name with the student pointer
}

void Trie::collect(TrieNode* node, Student** studentList, int& index) {
    if (node == nullptr) {
        return;
    }
    // If this node marks the end of a name, add the student to our list
    if (node->studentPtr != nullptr) {
        studentList[index++] = node->studentPtr;
    }
    // Recur for all children
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        collect(node->children[i], studentList, index);
    }
}

void Trie::getSortedStudents(Student** studentList) {
    int index = 0;
    collect(root, studentList, index);
}