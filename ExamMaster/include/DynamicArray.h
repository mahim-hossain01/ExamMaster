// ============================================================
//  DynamicArray.h  —  A manual resizable array (replaces vector)
//
//  PURPOSE:
//    This is our custom data structure that works like
//    std::vector but is implemented from scratch.
//
//  WHY:
//    The project rules say: no STL containers.
//    So instead of vector<Student>, we use DynamicArray<Student>.
//
//  KEY CONCEPT: Template Class
//    'template <typename T>' means this class works for ANY type.
//    DynamicArray<Student>, DynamicArray<Question>, etc.
//    all use the SAME code — the compiler generates a copy
//    for each type automatically.
//
//  IMPLEMENTATION NOTE:
//    Because this is a template class, ALL code (declaration
//    AND implementation) must stay in the .h file.
//    The compiler needs to see the full template definition
//    when it instantiates it for a specific type.
// ============================================================

#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdexcept>   // for std::out_of_range

template <typename T>
class DynamicArray {
private:
    T*     data;       // Raw heap-allocated array of type T
    int    size;       // Current number of elements stored
    int    capacity;   // Current maximum capacity of the array

    // --------------------------------------------------------
    //  resize()  —  PRIVATE helper
    //  Doubles the capacity when the array is full.
    //  This is the same strategy used by std::vector internally.
    // --------------------------------------------------------
    void resize() {
        int newCapacity = capacity * 2;

        // 1. Allocate a new, larger array on the heap
        T* newData = new T[newCapacity];

        // 2. Copy all existing elements to the new array
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        // 3. Free the old array from memory
        delete[] data;

        // 4. Point to the new array and update capacity
        data     = newData;
        capacity = newCapacity;
    }

public:
    // --------------------------------------------------------
    //  Constructor
    //  Starts with a small initial capacity (default: 4)
    // --------------------------------------------------------
    DynamicArray(int initialCapacity = 4)
        : size(0), capacity(initialCapacity)
    {
        data = new T[capacity];
    }

    // --------------------------------------------------------
    //  Copy Constructor
    //  Called when: DynamicArray<T> b = a;
    //  We MUST do a deep copy (copy the actual data, not just
    //  the pointer) to avoid two objects sharing the same array.
    // --------------------------------------------------------
    DynamicArray(const DynamicArray<T>& other)
        : size(other.size), capacity(other.capacity)
    {
        data = new T[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // --------------------------------------------------------
    //  Copy Assignment Operator
    //  Called when: DynamicArray<T> b; b = a;
    // --------------------------------------------------------
    DynamicArray<T>& operator=(const DynamicArray<T>& other) {
        if (this == &other) return *this;  // self-assignment guard

        delete[] data;  // free old memory first

        size     = other.size;
        capacity = other.capacity;
        data     = new T[capacity];

        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
        return *this;
    }

    // --------------------------------------------------------
    //  Destructor
    //  MUST delete the heap-allocated array to prevent memory leak.
    // --------------------------------------------------------
    ~DynamicArray() {
        delete[] data;
    }

    // --------------------------------------------------------
    //  pushBack()  —  Add an element to the end
    //  Equivalent to std::vector::push_back()
    // --------------------------------------------------------
    void pushBack(const T& element) {
        if (size == capacity) {
            resize();   // Expand before adding
        }
        data[size] = element;
        size++;
    }

    // --------------------------------------------------------
    //  removeAt()  —  Remove element at a given index
    //  Shifts all elements after it one position to the left.
    // --------------------------------------------------------
    void removeAt(int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("DynamicArray: index out of range");
        }
        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];
        }
        size--;
    }

    // --------------------------------------------------------
    //  operator[]  —  Access element by index (like array syntax)
    //  Provides both read (const) and write (non-const) versions.
    // --------------------------------------------------------
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("DynamicArray: index out of range");
        }
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw std::out_of_range("DynamicArray: index out of range");
        }
        return data[index];
    }

    // --------------------------------------------------------
    //  getSize()     — How many elements are currently stored
    //  getCapacity() — How many elements CAN be stored before resize
    //  isEmpty()     — Returns true if no elements stored
    //  clear()       — Resets the array (keeps memory, resets size)
    // --------------------------------------------------------
    int  getSize()     const { return size; }
    int  getCapacity() const { return capacity; }
    bool isEmpty()     const { return size == 0; }

    void clear() {
        size = 0;
    }
};

#endif // DYNAMIC_ARRAY_H
