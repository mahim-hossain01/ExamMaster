// ============================================================
//  LinkedList.h  —  Singly Linked List (manual, no STL)
//
//  PURPOSE:
//    Stores a student's exam result history as a chain of nodes.
//    Each node holds one Result and a pointer to the next node.
//
//  WHY LINKED LIST (not DynamicArray) for history?
//    - Insertion at the front is O(1) — newest result first
//    - No pre-allocated memory wasted
//    - Demonstrates a second data structure for university marks
//
//  STRUCTURE OF ONE NODE:
//
//    ┌─────────────────┐    ┌─────────────────┐
//    │  data: Result   │    │  data: Result   │
//    │  next: ─────────┼───►│  next: nullptr  │
//    └─────────────────┘    └─────────────────┘
//       (head)                  (tail)
//
//  Like DynamicArray, this is a template class — all code
//  stays in the .h file.
// ============================================================

#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>

template <typename T>
class LinkedList {
private:
    // --------------------------------------------------------
    //  Node  —  the building block of the linked list
    //  Each node stores one piece of data and a pointer
    //  to the next node in the chain.
    // --------------------------------------------------------
    struct Node {
        T     data;    // The actual data stored in this node
        Node* next;    // Pointer to the next node (nullptr if last)

        // Node constructor — initialize data and set next to null
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;   // Pointer to the FIRST node in the list
    int   size;   // Number of nodes currently in the list

public:
    // --------------------------------------------------------
    //  Constructor — an empty list has no nodes
    // --------------------------------------------------------
    LinkedList() : head(nullptr), size(0) {}

    // --------------------------------------------------------
    //  Copy Constructor — deep copy every node
    // --------------------------------------------------------
    LinkedList(const LinkedList<T>& other) : head(nullptr), size(0) {
        Node* current = other.head;
        // We need to append in order, so use a tail pointer
        Node* tail = nullptr;
        while (current != nullptr) {
            Node* newNode = new Node(current->data);
            if (tail == nullptr) {
                head = newNode;
            } else {
                tail->next = newNode;
            }
            tail    = newNode;
            current = current->next;
            size++;
        }
    }

    // --------------------------------------------------------
    //  Copy Assignment Operator
    // --------------------------------------------------------
    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this == &other) return *this;
        clear();   // free existing nodes first

        Node* current = other.head;
        Node* tail    = nullptr;
        while (current != nullptr) {
            Node* newNode = new Node(current->data);
            if (tail == nullptr) head = newNode;
            else tail->next = newNode;
            tail    = newNode;
            current = current->next;
            size++;
        }
        return *this;
    }

    // --------------------------------------------------------
    //  Destructor — walk the list and delete every node
    // --------------------------------------------------------
    ~LinkedList() {
        clear();
    }

    // --------------------------------------------------------
    //  pushFront()  —  Insert at the beginning (O(1))
    //  New result becomes the head — most recent result first.
    // --------------------------------------------------------
    void pushFront(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = head;   // new node points to old head
        head          = newNode; // new node IS the new head
        size++;
    }

    // --------------------------------------------------------
    //  pushBack()  —  Insert at the end (O(n))
    //  Walk to the last node, then attach new node.
    // --------------------------------------------------------
    void pushBack(const T& value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }

    // --------------------------------------------------------
    //  get()  —  Access element at index (O(n))
    //  0 = head (most recent), size-1 = tail (oldest)
    // --------------------------------------------------------
    T& get(int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("LinkedList: index out of range");
        }
        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    const T& get(int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("LinkedList: index out of range");
        }
        Node* current = head;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    // --------------------------------------------------------
    //  clear()  —  Delete all nodes and reset to empty list
    // --------------------------------------------------------
    void clear() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        size = 0;
    }

    // --------------------------------------------------------
    //  Accessors
    // --------------------------------------------------------
    int  getSize()  const { return size; }
    bool isEmpty()  const { return size == 0; }
};

#endif // LINKED_LIST_H
