#ifndef STACK_H
#define STACK_H

#include <iostream>

using namespace std;

// Store the Previous Answer and Its Question Position
struct AnswerRecord {
    int questionIndex;
    int previousAnswer;
};

// Node Creation for Stack
class StackNode {
public:
    AnswerRecord data;
    StackNode* next;

    // Node Constructor
    StackNode(AnswerRecord value) {
        data = value;
        next = nullptr;
    }
};

// Stack Class to Maintain Previous Answer Changes
class Stack {
private:
    StackNode* top;

public:
    // Constructor
    Stack();

    // Push a Previous Answer Record into the Stack
    void push(AnswerRecord value);

    // Remove the Top Record and Return Its Data
    bool pop(AnswerRecord &value);

    // Check Whether the Stack is Empty
    bool isEmpty() const;

    // Delete All Nodes from the Stack
    void clear();

    // Destructor
    ~Stack();
};

#endif
