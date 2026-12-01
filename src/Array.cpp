#include "Array.h"
#include <cstdlib>

// Array Constructor: Initially the Array Contains No Questions
Array::Array() {
    n = 0;
}

// Insert a Question into the Array
bool Array::insert(Question question) {

    // Check Whether the Array is Full
    if (n == SIZE) {
        cout << "Array is Full!" << endl;
        return false;
    }

    // Store the Question at the Next Empty Position
    arr[n] = question;

    // Increase the Array Size
    n++;

    return true;
}

// Return a Question from the Given Index
Question Array::get(int index) const {

    // Check Whether the Index is Valid
    if (index < 0 || index >= n) {
        return Question();
    }

    return arr[index];
}

// Return the Current Array Size
int Array::getSize() const {
    return n;
}

// Reset the Array Size to Zero
void Array::clear() {
    n = 0;
}

// Shuffle Questions Using the Fisher-Yates Method
void Array::shuffle() {

    // Start from the Last Element and Move Backward
    for (int i = n - 1; i > 0; i--) {

        // Select a Random Index from the Remaining Positions
        int j = rand() % (i + 1);

        // Swap the Two Questions
        Question temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}
