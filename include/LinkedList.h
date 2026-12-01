#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <QList>
#include "Question.h"

using namespace std;

// Node Creation for LinkedList
class Node {
public:
    Question data;
    Node* next;

    // Node Constructor
    Node(Question value) {
        data = value;
        next = NULL;
    }
};

// LinkedList Class for Question Bank Management
class LinkedList {
private:
    Node* head;

public:
    // Constructor
    LinkedList();

    // Insert a Question at the Beginning of the List
    void insertAtHead(Question value);

    // Insert a Question at the End of the List
    void insertAtTail(Question value);

    // Insert a Question at a Specific Position
    void insertAtPosition(Question value, int pos);

    // Delete the First Node
    void deleteAtHead();

    // Delete the Last Node
    void deleteAtTail();

    // Delete a Question Using Its ID
    bool deleteQuestion(int id);

    // Update an Existing Question Using Its ID
    bool updateQuestion(int id, Question value);

    // Search for a Question Using Its ID
    bool searchQuestion(int id, Question &value);

    // Return All Questions from the Linked List
    QList<Question> getAllQuestions() const;

    // Count the Total Number of Questions
    int countQuestions() const;

    // Destructor
    ~LinkedList();
};

#endif
