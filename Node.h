// ============================================================================
// Node.h  --  Generic node of a singly LINKED sequence
// ----------------------------------------------------------------------------
// A node stores one element ('data') and a pointer to the next node ('next').
// Chaining nodes gives a sequence in "scattered" (non-contiguous) memory.
// ============================================================================

#ifndef NODE_H
#define NODE_H

#include <ostream>   // needed for the operator<< below

template <typename T>
class Node {
public:
    T data;           // the element stored in this node
    Node<T>* next;    // pointer to the next node (nullptr if this is the last one)

    // Constructor. 'next' has a default value, so Node<int>(5) creates a node
    // with data 5 that points to nothing (nullptr = null pointer).
    Node(T data, Node<T>* next = nullptr) {
        this->data = data;   // "this->" distinguishes the attribute from the parameter
        this->next = next;
    }

    // operator<<: prints ONLY the data of the node (not the whole chain).
    friend std::ostream& operator<<(std::ostream& out, const Node<T>& node) {
        out << node.data;
        return out;
    }
};

#endif // NODE_H
