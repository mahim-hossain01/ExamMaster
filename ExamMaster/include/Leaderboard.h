// ============================================================
//  Leaderboard.h  —  Student Ranking via Custom Max-Heap
//
//  PURPOSE:
//    Ranks students from highest average score to lowest.
//    Uses a manual Max-Heap (Priority Queue) built on top of
//    DynamicArray<Student> — no STL priority_queue or sort!
//
//  HOW MAX-HEAP WORKS:
//    A Max-Heap is a complete binary tree stored in an array:
//      - Parent of index i      : (i - 1) / 2
//      - Left child of index i  : 2 * i + 1
//      - Right child of index i : 2 * i + 2
//    The highest-scoring student is always at index 0 (the root).
//    Repeatedly extracting the root gives us descending order!
// ============================================================

#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "DynamicArray.h"
#include "Student.h"

class Leaderboard {
private:
    DynamicArray<Student> heap;   // Underlying array for the binary heap

    // --------------------------------------------------------
    //  Heap helper functions
    // --------------------------------------------------------
    void swapStudents(int i, int j);
    void heapifyUp(int index);     // Restores heap property upward after insert
    void heapifyDown(int index);   // Restores heap property downward after extract

    // Comparison helper: returns true if student a ranks higher than b
    bool hasHigherRank(const Student& a, const Student& b) const;

public:
    // --------------------------------------------------------
    //  Constructor — builds a Max-Heap from an array of students
    // --------------------------------------------------------
    Leaderboard(const DynamicArray<Student>& students);

    // --------------------------------------------------------
    //  insert() — add one student into the Max-Heap (O(log n))
    // --------------------------------------------------------
    void insert(const Student& s);

    // --------------------------------------------------------
    //  extractTop() — remove and return the highest-scoring
    //  student (O(log n))
    // --------------------------------------------------------
    Student extractTop();

    // --------------------------------------------------------
    //  isEmpty() / getSize()
    // --------------------------------------------------------
    bool isEmpty() const;
    int  getSize() const;

    // --------------------------------------------------------
    //  display() — prints the ranked leaderboard table
    // --------------------------------------------------------
    void display();
};

#endif // LEADERBOARD_H
