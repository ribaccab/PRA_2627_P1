// ============================================================================
// testListArray.cpp  --  Test program for ListArray<int>
// ============================================================================

#include <iostream>
#include <stdexcept>
#include "ListArray.h"

int main() {
    ListArray<int> list;   // an empty list of ints (array version)

    std::cout << "Empty list: " << list << std::endl;
    std::cout << "empty()? " << (list.empty() ? "yes" : "no") << std::endl;

    // append() adds at the end, prepend() at the start.
    list.append(10);
    list.append(20);
    list.append(30);      // this one forces the array to grow (MINSIZE = 2)
    list.prepend(5);
    std::cout << "After append 10,20,30 and prepend 5: " << list << std::endl;

    // insert() in the middle.
    list.insert(2, 15);
    std::cout << "After insert(2, 15): " << list << std::endl;
    std::cout << "size() = " << list.size() << std::endl;

    // get() and operator[].
    std::cout << "get(0) = " << list.get(0) << std::endl;
    std::cout << "list[3] = " << list[3] << std::endl;

    // search(): found and not found.
    std::cout << "search(20) = " << list.search(20) << std::endl;
    std::cout << "search(99) = " << list.search(99) << std::endl;

    // remove(): returns the removed element.
    std::cout << "remove(1) returned " << list.remove(1) << std::endl;
    std::cout << "List now: " << list << std::endl;

    // Error cases: each one must throw std::out_of_range.
    try {
        list.get(100);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception (get): " << e.what() << std::endl;
    }
    try {
        list.insert(-1, 7);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception (insert): " << e.what() << std::endl;
    }
    try {
        list.remove(list.size());
    } catch (const std::out_of_range& e) {
        std::cout << "Caught exception (remove): " << e.what() << std::endl;
    }

    // Remove everything to test shrinking of the array.
    while (!list.empty()) {
        list.remove(0);
    }
    std::cout << "After removing all: " << list << std::endl;

    return 0;
}
