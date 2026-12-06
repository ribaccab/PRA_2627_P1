// ============================================================================
// testNode.cpp  --  Test program for Node<T>
// ============================================================================

#include <iostream>
#include <string>
#include "Node.h"

int main() {
    // Build a chain by hand:  [1] -> [2] -> [3] -> nullptr
    Node<int>* n3 = new Node<int>(3);        // last node (next defaults to nullptr)
    Node<int>* n2 = new Node<int>(2, n3);    // points to n3
    Node<int>* n1 = new Node<int>(1, n2);    // points to n2

    // Walk the chain from the first node until we reach nullptr.
    Node<int>* current = n1;
    while (current != nullptr) {
        std::cout << "Node: " << *current << std::endl;   // uses operator<<
        current = current->next;
    }

    // Nodes are generic: here is one that stores a string.
    Node<std::string> sNode("hello");
    std::cout << "String node: " << sNode << std::endl;
    std::cout << "Is its next null? " << (sNode.next == nullptr ? "yes" : "no") << std::endl;

    // Free the memory of the dynamic nodes (new -> delete).
    delete n1;
    delete n2;
    delete n3;

    return 0;
}
