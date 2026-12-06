// ============================================================================
// Drawing.h  --  Declaration of Drawing: a collection of 2D figures
// ----------------------------------------------------------------------------
// The figures are kept in a List<Shape*>. The ORDER of the list is the
// precedence: first element = in FRONT, last element = at the BACK.
// Because the list is stored through the abstract interface List<T>, we can
// choose ListArray or ListLinked just by changing one line in Drawing.cpp.
// ============================================================================

#ifndef DRAWING_H
#define DRAWING_H

#include "List.h"
#include "ListLinked.h"
#include "Shape.h"
#include "Circle.h"
#include "Square.h"

class Drawing {
private:
    List<Shape*>* shapes;   // pointer to the list that stores the figures
                            // (Shape* = pointer, so polymorphism works)

public:
    Drawing();              // creates the (empty) list in dynamic memory
    ~Drawing();             // frees the list (NOT the figures themselves)

    // A Drawing owns a raw pointer, so copying it would be dangerous.
    // We forbid copies explicitly.
    Drawing(const Drawing&) = delete;
    Drawing& operator=(const Drawing&) = delete;

    void add_front(Shape* shape);             // new figure goes to the FRONT
    void add_back(Shape* shape);              // new figure goes to the BACK
    void print_all();                         // prints every figure, front to back
    double get_area_all_circles();            // total area of the circles only
    void move_squares(double incX, double incY);   // translates only the squares
};

#endif // DRAWING_H
