// ============================================================================
// Drawing.cpp  --  Implementation of Drawing
// ============================================================================

#include <iostream>
#include "Drawing.h"

// Constructor: create the list. Here we choose the linked implementation;
// to use the array one, write  new ListArray<Shape*>()  (and include ListArray.h).
Drawing::Drawing() {
    shapes = new ListLinked<Shape*>();
}

// Destructor: delete the list. Because ~List() is virtual, the destructor of
// ListLinked runs and frees its nodes. The Shape objects were created by the
// caller (with new), so the caller is responsible for deleting them.
Drawing::~Drawing() {
    delete shapes;
}

// Front of the drawing = beginning of the list.
void Drawing::add_front(Shape* shape) {
    shapes->prepend(shape);
}

// Back of the drawing = end of the list.
void Drawing::add_back(Shape* shape) {
    shapes->append(shape);
}

// Prints all figures from front to back.
void Drawing::print_all() {
    for (int i = 0; i < shapes->size(); i++) {
        Shape* s = shapes->get(i);   // get the pointer at position i
        s->print();                  // virtual call: runs Circle/Rectangle/Square print()
    }
}

// Sums the areas of the circles only.
double Drawing::get_area_all_circles() {
    double total = 0.0;
    for (int i = 0; i < shapes->size(); i++) {
        // dynamic_cast checks the REAL type at run time: it returns a valid
        // pointer if the figure is a Circle and nullptr otherwise.
        Circle* c = dynamic_cast<Circle*>(shapes->get(i));
        if (c != nullptr) {
            total += c->area();
        }
    }
    return total;
}

// Moves only the squares. Rectangles are NOT moved (a plain Rectangle cannot be
// cast to Square, so dynamic_cast gives nullptr for it).
void Drawing::move_squares(double incX, double incY) {
    for (int i = 0; i < shapes->size(); i++) {
        Square* sq = dynamic_cast<Square*>(shapes->get(i));
        if (sq != nullptr) {
            sq->translate(incX, incY);
        }
    }
}
