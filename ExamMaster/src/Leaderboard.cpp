// ============================================================
//  Leaderboard.cpp  —  Max-Heap Priority Queue Implementation
// ============================================================

#include "../include/Leaderboard.h"
#include <iostream>
#include <iomanip>

// --------------------------------------------------------
//  Constructor
//  Inserts all students into the Max-Heap one by one.
// --------------------------------------------------------
Leaderboard::Leaderboard(const DynamicArray<Student>& students) {
    for (int i = 0; i < students.getSize(); i++) {
        insert(students[i]);
    }
}

// --------------------------------------------------------
//  swapStudents()
// --------------------------------------------------------
void Leaderboard::swapStudents(int i, int j) {
    Student temp = heap[i];
    heap[i]      = heap[j];
    heap[j]      = temp;
}

// --------------------------------------------------------
//  hasHigherRank()
//  Primary key   : averageScore (higher is better)
//  Tie-breaker   : totalExamsTaken (more exams is better)
// --------------------------------------------------------
bool Leaderboard::hasHigherRank(const Student& a, const Student& b) const {
    if (a.getAverageScore() != b.getAverageScore()) {
        return a.getAverageScore() > b.getAverageScore();
    }
    return a.getTotalExamsTaken() > b.getTotalExamsTaken();
}

// --------------------------------------------------------
//  heapifyUp()
//  Used after inserting at the end of the array.
//  Moves the element up while it is greater than its parent.
// --------------------------------------------------------
void Leaderboard::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (hasHigherRank(heap[index], heap[parent])) {
            swapStudents(index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

// --------------------------------------------------------
//  heapifyDown()
//  Used after removing the root (index 0).
//  Moves the new root down until heap order is restored.
// --------------------------------------------------------
void Leaderboard::heapifyDown(int index) {
    int n = heap.getSize();
    while (true) {
        int left    = 2 * index + 1;
        int right   = 2 * index + 2;
        int largest = index;

        if (left < n && hasHigherRank(heap[left], heap[largest])) {
            largest = left;
        }
        if (right < n && hasHigherRank(heap[right], heap[largest])) {
            largest = right;
        }

        if (largest != index) {
            swapStudents(index, largest);
            index = largest;
        } else {
            break;
        }
    }
}

// --------------------------------------------------------
//  insert() — O(log n)
// --------------------------------------------------------
void Leaderboard::insert(const Student& s) {
    heap.pushBack(s);
    heapifyUp(heap.getSize() - 1);
}

// --------------------------------------------------------
//  extractTop() — O(log n)
//  Takes the root (highest rank), replaces it with the
//  last element, removes the last slot, and heapifies down.
// --------------------------------------------------------
Student Leaderboard::extractTop() {
    Student top = heap[0];
    int lastIdx = heap.getSize() - 1;
    heap[0] = heap[lastIdx];
    heap.removeAt(lastIdx);

    if (!heap.isEmpty()) {
        heapifyDown(0);
    }
    return top;
}

bool Leaderboard::isEmpty() const { return heap.isEmpty(); }
int  Leaderboard::getSize() const { return heap.getSize(); }

// --------------------------------------------------------
//  display()
//  Extracts students in descending order and prints a table.
//  Works on a copy so the heap can still be inspected if needed.
// --------------------------------------------------------
void Leaderboard::display() {
    std::cout << "\n";
    std::cout << "  =====================================================\n";
    std::cout << "                   STUDENT LEADERBOARD                 \n";
    std::cout << "  =====================================================\n";

    if (heap.isEmpty()) {
        std::cout << "  No students found in the system.\n";
        std::cout << "  =====================================================\n";
        return;
    }

    std::cout << "  " << std::left
              << std::setw(6)  << "Rank"
              << std::setw(10) << "ID"
              << std::setw(20) << "Name"
              << std::setw(8)  << "Exams"
              << std::setw(10) << "Avg (%)" << "\n";
    std::cout << "  -----------------------------------------------------\n";

    // Make a temporary copy so extractTop() doesn't empty this object
    Leaderboard copy(*this);
    int rank = 1;
    while (!copy.isEmpty()) {
        Student s = copy.extractTop();
        std::cout << "  " << std::left
                  << std::setw(6)  << rank
                  << std::setw(10) << s.getUserID()
                  << std::setw(20) << s.getName()
                  << std::setw(8)  << s.getTotalExamsTaken()
                  << std::fixed << std::setprecision(1)
                  << s.getAverageScore() << "%\n";
        rank++;
    }
    std::cout << "  =====================================================\n";
}
