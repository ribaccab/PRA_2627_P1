// ============================================================================
// List.h  --  Generic abstract interface for a LIST
// ----------------------------------------------------------------------------
// This class has NO implementation: it only says WHAT a list must be able to
// do. ListArray and ListLinked decide HOW. A class whose methods are all
// "pure virtual" (= 0) is abstract and cannot be instantiated.
// ============================================================================

#ifndef LIST_H      // include guard: read this file only once
#define LIST_H

// "template <typename T>" makes the class generic: T stands for any type
// (int, double, std::string, Shape*...) chosen when the class is used.
template <typename T>
	class List {
	public:
		// "= 0" makes a method pure virtual: no body here, and every concrete
		// derived class MUST implement it.

		// Inserts e at position pos. Valid pos: [0, size()], otherwise std::out_of_range.
		virtual void insert(int pos, T e) = 0;
		// Inserts e at the end of the list.
		virtual void append(T e) = 0;
		// Inserts e at the beginning of the list.
		virtual void prepend(T e) = 0;
		// Removes and returns the element at pos. Valid pos: [0, size()-1].
		virtual T remove(int pos) = 0;
		// Returns the element at pos without removing it. Valid pos: [0, size()-1].
		virtual T get(int pos) = 0;
		// Returns the position of the first occurrence of e, or -1 if not found.
		virtual int search(T e) = 0;
		// Returns true if the list has no elements.
		virtual bool empty() = 0;
		// Returns the number of elements.
		virtual int size() = 0;
		// Virtual destructor, so deleting a derived object through a List<T>*
		// also runs the derived destructor.
		// FIX: your version was "= 0" (pure) with no body, which makes the
		// linker fail ("undefined reference to List<T>::~List()") as soon as a
		// derived class is destroyed. The assignment asks for "= default".
		virtual ~List() = default;
};

#endif
