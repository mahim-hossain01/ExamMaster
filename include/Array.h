#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include "Question.h"

using namespace std;

// Maximum Number of Questions that the Array Can Store
#define SIZE 100

// Array Class to Store Questions for One Examination
class Array {
private:
    Question arr[SIZE];
    int n;

public:
    // Constructor
    Array();

    // Insert a Question at the Next Available Index
    bool insert(Question question);

    // Return a Question from a Specific Index
    Question get(int index) const;

    // Return the Current Number of Questions
    int getSize() const;

    // Reset the Array Size
    void clear();

    // Change the Order of Questions Randomly
    void shuffle();
};

#endif
