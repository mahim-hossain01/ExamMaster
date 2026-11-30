#include "LinkedList.h"

// LinkedList Constructor: Initially Head Points to NULL
LinkedList::LinkedList() {
    head = NULL;
}

// Insert Question at Head
void LinkedList::insertAtHead(Question value) {

    // Create a New Node
    Node* newNode = new Node(value);

    // Connect the New Node with the Current Head
    newNode->next = head;

    // Update Head Pointer
    head = newNode;
}

// Insert Question at Tail
void LinkedList::insertAtTail(Question value) {

    // Create a New Node
    Node* newNode = new Node(value);

    // If the List is Empty, Make the New Node the Head
    if (head == NULL) {
        head = newNode;
        return;
    }

    // Start Traversal from the Head Node
    Node* temp = head;

    // Move to the Last Node
    while (temp->next != NULL) {
        temp = temp->next;
    }

    // Connect the Last Node with the New Node
    temp->next = newNode;
}

// Insert Question at a Specific Position (1-Based)
void LinkedList::insertAtPosition(Question value, int pos) {

    // Check Whether the Position is Valid
    if (pos < 1) {
        cout << "Invalid position!" << endl;
        return;
    }

    // If Position is 1, Insert at Head
    if (pos == 1) {
        insertAtHead(value);
        return;
    }

    // Find the Node Before the Required Position
    Node* temp = head;

    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    // Check Whether the Position Exists
    if (temp == NULL) {
        cout << "Invalid position!" << endl;
        return;
    }

    // Create and Connect the New Node
    Node* newNode = new Node(value);
    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete the First Node of the List
void LinkedList::deleteAtHead() {

    // Check Whether the List is Empty
    if (head == NULL) {
        return;
    }

    // Store the Current Head Temporarily
    Node* temp = head;

    // Move Head to the Next Node
    head = head->next;

    // Delete the Previous Head Node
    delete temp;
}

// Delete the Last Node of the List
void LinkedList::deleteAtTail() {

    // Check Whether the List is Empty
    if (head == NULL) {
        return;
    }

    // If There is Only One Node
    if (head->next == NULL) {
        delete head;
        head = NULL;
        return;
    }

    // Find the Second-Last Node
    Node* temp = head;

    while (temp->next->next != NULL) {
        temp = temp->next;
    }

    // Delete the Last Node
    delete temp->next;
    temp->next = NULL;
}

// Find and Delete a Question Using Its ID
bool LinkedList::deleteQuestion(int id) {

    // Check Whether the List is Empty
    if (head == NULL) {
        return false;
    }

    // Check Whether the First Node Contains the Required ID
    if (head->data.id == id) {
        deleteAtHead();
        return true;
    }

    // Search for the Node Before the Required Node
    Node* temp = head;

    while (temp->next != NULL && temp->next->data.id != id) {
        temp = temp->next;
    }

    // If the Question Does Not Exist
    if (temp->next == NULL) {
        return false;
    }

    // Delete the Required Node
    Node* target = temp->next;
    temp->next = target->next;
    delete target;

    return true;
}

// Find a Question and Replace Its Data
bool LinkedList::updateQuestion(int id, Question value) {
    Node* temp = head;

    // Traverse the List to Find the Question
    while (temp != NULL) {

        if (temp->data.id == id) {
            temp->data = value;
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// Search the List and Return the Matching Question
bool LinkedList::searchQuestion(int id, Question &value) {
    Node* temp = head;

    // Traverse the List
    while (temp != NULL) {

        if (temp->data.id == id) {
            value = temp->data;
            return true;
        }

        temp = temp->next;
    }

    return false;
}

// Traverse the List and Copy All Questions into a QList
QList<Question> LinkedList::getAllQuestions() const {
    QList<Question> list;
    Node* temp = head;

    while (temp != NULL) {
        list.append(temp->data);
        temp = temp->next;
    }

    return list;
}

// Count the Total Number of Nodes in the List
int LinkedList::countQuestions() const {
    int count = 0;
    Node* temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

// Destructor: Delete All Remaining Nodes to Free Memory
LinkedList::~LinkedList() {

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}
