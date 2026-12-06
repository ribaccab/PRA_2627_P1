// ============================================================================
// ListLinked.h  --  List implemented with LINKED NODES (scattered memory)
// ----------------------------------------------------------------------------
// Only a pointer to the first node ('first') is stored; every node points to
// the next one. Inserting/removing at the front is cheap (no shifting), but
// reaching position i requires walking i nodes, so get() is slower than in
// ListArray.
// ============================================================================

#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

private:
    Node<T>* first;   // pointer to the first node (nullptr when the list is empty)
    int n;            // number of elements (nodes) in the list

public:
    // Constructor: an empty list has no first node.
    ListLinked() {
        first = nullptr;
        n = 0;
    }

    // Destructor: frees every node, one by one.
    // Strategy (from the slides): remember the next node, delete the current
    // one, and move on, until we reach the end.
    ~ListLinked() override {
        while (first != nullptr) {
            Node<T>* aux = first->next;   // 1) remember the next node
            delete first;                 // 2) free the current first node
            first = aux;                  // 3) the next node becomes the first
        }
    }

    // insert(): puts e at position pos.
    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) {
            throw std::out_of_range("insert: invalid position");
        }
        if (pos == 0) {
            // Insert at the beginning: the new node points to the old first,
            // and becomes the new first.
            first = new Node<T>(e, first);
        } else {
            // Walk to the node located just BEFORE the insertion point.
            Node<T>* prev = first;
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            // New node points to what prev pointed to; prev points to the new node.
            prev->next = new Node<T>(e, prev->next);
        }
        n++;
    }

    // append(): insert at the end.
    void append(T e) override {
        insert(n, e);
    }

    // prepend(): insert at the beginning.
    void prepend(T e) override {
        insert(0, e);
    }

    // remove(): unlinks the node at pos, frees it and returns its data.
    T remove(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("remove: invalid position");
        }
        Node<T>* toDelete;                 // the node that will be removed
        if (pos == 0) {
            toDelete = first;              // first node is the one to remove
            first = first->next;           // second node becomes the first
        } else {
            Node<T>* prev = first;         // find the node before the target
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            toDelete = prev->next;         // the target node
            prev->next = toDelete->next;   // skip it in the chain
        }
        T value = toDelete->data;          // save its data before freeing
        delete toDelete;                   // free the node memory
        n--;
        return value;
    }

    // get(): returns the data at position pos (walks pos nodes).
    T get(int pos) override {
        if (pos < 0 || pos >= n) {
            throw std::out_of_range("get: invalid position");
        }
        Node<T>* current = first;
        for (int i = 0; i < pos; i++) {
            current = current->next;
        }
        return current->data;
    }

    // search(): returns the position of the first node holding e, or -1.
    int search(T e) override {
        Node<T>* current = first;
        int pos = 0;
        while (current != nullptr) {
            if (current->data == e) {
                return pos;
            }
            current = current->next;   // move to the next node
            pos++;
        }
        return -1;
    }

    // empty(): true if there are no elements.
    bool empty() override {
        return n == 0;
    }

    // size(): number of elements.
    int size() override {
        return n;
    }

    // operator[]: same as get(), allows list[i].
    T operator[](int pos) {
        return get(pos);   // get() already checks the position
    }

    // operator<<: prints the list like  List => [1, 2, 3]
    friend std::ostream& operator<<(std::ostream& out, const ListLinked<T>& list) {
        out << "List => [";
        Node<T>* current = list.first;
        while (current != nullptr) {
            out << current->data;
            if (current->next != nullptr) {
                out << ", ";
            }
            current = current->next;
        }
        out << "]";
        return out;
    }
};

#endif // LISTLINKED_H
