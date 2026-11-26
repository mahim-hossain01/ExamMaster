// ============================================================
//  Stack.h  —  Manual LIFO Stack (replaces std::stack)
//
//  PURPOSE:
//    Implements a Last-In, First-Out (LIFO) stack from scratch
//    using linked nodes (no STL stack or vector).
//
//  USED FOR:
//    Storing missed/skipped questions during an exam so the
//    student can review them one by one after finishing.
//
//  COMPLEXITY:
//    - push() : O(1)
//    - pop()  : O(1)
//    - peek() : O(1)
// ============================================================

#ifndef STACK_H
#define STACK_H

#include <stdexcept>

template <typename T>
class Stack {
private:
    // --------------------------------------------------------
    //  Node class (using class instead of struct)
    // --------------------------------------------------------
    class Node {
    public:
        T     data;
        Node* next;

        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* topNode;   // Points to the top element of the stack
    int   size;      // Number of elements currently in the stack

public:
    // --------------------------------------------------------
    //  Constructor
    // --------------------------------------------------------
    Stack() : topNode(nullptr), size(0) {}

    // --------------------------------------------------------
    //  Copy Constructor (deep copy)
    // --------------------------------------------------------
    Stack(const Stack<T>& other) : topNode(nullptr), size(0) {
        if (other.topNode == nullptr) return;

        // Copy nodes in order using a tail pointer
        Node* src = other.topNode;
        topNode   = new Node(src->data);
        Node* dst = topNode;
        src       = src->next;
        size      = 1;

        while (src != nullptr) {
            dst->next = new Node(src->data);
            dst       = dst->next;
            src       = src->next;
            size++;
        }
    }

    // --------------------------------------------------------
    //  Copy Assignment Operator
    // --------------------------------------------------------
    Stack<T>& operator=(const Stack<T>& other) {
        if (this == &other) return *this;
        clear();

        if (other.topNode == nullptr) return *this;

        Node* src = other.topNode;
        topNode   = new Node(src->data);
        Node* dst = topNode;
        src       = src->next;
        size      = 1;

        while (src != nullptr) {
            dst->next = new Node(src->data);
            dst       = dst->next;
            src       = src->next;
            size++;
        }
        return *this;
    }

    // --------------------------------------------------------
    //  Destructor
    // --------------------------------------------------------
    ~Stack() {
        clear();
    }

    // --------------------------------------------------------
    //  push()  —  Add an item onto the top of the stack (O(1))
    // --------------------------------------------------------
    void push(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = topNode;
        topNode       = newNode;
        size++;
    }

    // --------------------------------------------------------
    //  pop()  —  Remove and return the top item (O(1))
    // --------------------------------------------------------
    T pop() {
        if (isEmpty()) {
            throw std::out_of_range("Stack: cannot pop from empty stack");
        }
        Node* temp = topNode;
        T     val  = temp->data;
        topNode    = topNode->next;
        delete temp;
        size--;
        return val;
    }

    // --------------------------------------------------------
    //  peek()  —  View the top item without removing it (O(1))
    // --------------------------------------------------------
    const T& peek() const {
        if (isEmpty()) {
            throw std::out_of_range("Stack: cannot peek empty stack");
        }
        return topNode->data;
    }

    // --------------------------------------------------------
    //  clear()  —  Delete all nodes
    // --------------------------------------------------------
    void clear() {
        while (topNode != nullptr) {
            Node* temp = topNode;
            topNode    = topNode->next;
            delete temp;
        }
        size = 0;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int  getSize() const { return size; }
};

#endif // STACK_H
