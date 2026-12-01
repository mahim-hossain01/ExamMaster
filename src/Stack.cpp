#include "Stack.h"

// Stack Constructor: Initially Top Points to NULL
Stack::Stack() {
    top = nullptr;
}

// Push Previous Answer into Stack
void Stack::push(AnswerRecord value) {

    // Create a New Stack Node
    StackNode* newNode = new StackNode(value);

    // Connect the New Node with the Current Top
    newNode->next = top;

    // Update Top Pointer
    top = newNode;
}

// Pop the Previous Answer Record from Stack
bool Stack::pop(AnswerRecord &value) {

    // Check Whether the Stack is Empty
    if (top == nullptr) {
        cout << "Stack Underflow!" << endl;
        return false;
    }

    // Store the Current Top Node Temporarily
    StackNode* temp = top;

    // Copy the Previous Answer Data
    value = top->data;

    // Move Top Pointer to the Next Node
    top = top->next;

    // Delete the Previous Top Node
    delete temp;

    return true;
}

// Check Whether the Stack is Empty
bool Stack::isEmpty() const {
    return top == nullptr;
}

// Remove All Nodes from Stack
void Stack::clear() {

    while (top != nullptr) {
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }
}

// Destructor: Free All Remaining Stack Nodes
Stack::~Stack() {
    clear();
}
