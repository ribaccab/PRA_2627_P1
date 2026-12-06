// ============================================================================
// ListArray.h  --  List implemented with a CONTIGUOUS dynamic array
// ----------------------------------------------------------------------------
// The elements always occupy positions 0..n-1 of the array 'arr'. Because of
// that, insert() and remove() have to SHIFT elements to keep them contiguous.
// The array grows/shrinks automatically with resize().
// NOTE: in C++ a template class must have its declaration AND implementation
// in the same .h file (that is why there is no ListArray.cpp).
// ============================================================================

#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>     // std::ostream, needed for operator<<
#include <stdexcept>   // std::out_of_range exception
#include "List.h"      // the interface we implement

// ListArray<T> "is a" List<T>  ->  public inheritance.
template <typename T>
class ListArray : public List<T> {

private:
    T* arr;                       // pointer to the dynamic array that stores the elements
    int max;                      // current CAPACITY of the array (how many fit)
    int n;                        // current number of elements really stored
    static const int MINSIZE;     // minimum capacity (defined below, = 2)

    // resize(): changes the capacity of the array to new_size.
    // It is expensive (copies everything) so it is only called when needed.
    void resize(int new_size) {
        T* newArr = new T[new_size];          // 1) reserve a new array
        for (int i = 0; i < n; i++) {         // 2) copy the existing elements
            newArr[i] = arr[i];
        }
        delete[] arr;                         // 3) free the old array
        arr = newArr;                         // 4) point to the new array
        max = new_size;                       //    and remember its new size
    }

public:
    // Constructor: starts with an empty list and an array of MINSIZE slots.
    ListArray() {
        arr = new T[MINSIZE];   // reserve memory
        max = MINSIZE;          // capacity = minimum size
        n = 0;                  // no elements yet
    }

    // Destructor: frees the dynamic array when the list is destroyed.
    // "override" asks the compiler to check we really override List's destructor.
    ~ListArray() override {
        delete[] arr;
    }

    // ---- Methods inherited from List<T> ----

    // insert(): puts e in position pos, shifting the following elements right.
    void insert(int pos, T e) override {
        // pos == n is allowed (it means "at the end").
        if (pos < 0 || pos > n) {
            throw std::out_of_range("insert: invalid position");
        }
        // If the array is full, double its capacity first.
        if (n == max) {
            resize(max * 2);
        }
        // Shift elements from the last one down to pos one place to the right,
        // starting from the end so we do not overwrite anything.
        for (int i = n; i > pos; i--) {
            arr[i] = arr[i - 1];
        }
        arr[pos] = e;   // put the new element in the gap
        n++;            // one more element
    }

    // append(): insert at the end (position n).
    void append(T e) override {
        insert(n, e);
    }

    // prepend(): insert at the start (position 0).
    void prepend(T e) override {
        insert(0, e);
    }

    // remove(): deletes the element at pos and returns it.
    T remove(int pos) override {
        // Valid positions are 0..n-1 (n is NOT valid here).
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("remove: invalid position");
        }
        T removed = arr[pos];                // save it to return it later
        for (int i = pos; i < n - 1; i++) {  // shift the following elements left
            arr[i] = arr[i + 1];
        }
        n--;                                 // one element less
        // If the array is mostly empty (less than 1/4 used), shrink it to half,
        // but never below MINSIZE.
        if (n < max / 4 && max / 2 >= MINSIZE) {
            resize(max / 2);
        }
        return removed;
    }

    // get(): returns the element at pos (the list is not modified).
    T get(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("get: invalid position");
        }
        return arr[pos];
    }

    // search(): linear search; returns the first position where e appears or -1.
    int search(T e) override {
        for (int i = 0; i < n; i++) {
            if (arr[i] == e) {   // requires T to support operator==
                return i;
            }
        }
        return -1;   // not found
    }

    // empty(): true when there are no elements.
    bool empty() override {
        return n == 0;
    }

    // size(): number of elements stored.
    int size() override {
        return n;
    }

    // ---- Additional methods ----

    // operator[]: lets us write list[i] instead of list.get(i).
    T operator[](int pos) {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("operator[]: invalid position");
        }
        return arr[pos];
    }

    // operator<<: prints the list, e.g.  List => [1, 2, 3]
    // "friend" means this is NOT a member, but it may access private data.
    // It is defined inside the class so templates work without extra syntax.
    friend std::ostream& operator<<(std::ostream& out, const ListArray<T>& list) {
        out << "List => [";
        for (int i = 0; i < list.n; i++) {
            out << list.arr[i];
            if (i < list.n - 1) {
                out << ", ";     // comma between elements, but not after the last
            }
        }
        out << "]";
        return out;              // return the stream so calls can be chained
    }
};

// Definition of the static constant MINSIZE (= 2) for every T.
template <typename T>
const int ListArray<T>::MINSIZE = 2;

#endif // LISTARRAY_H
