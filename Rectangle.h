// ============================================================================
// Rectangle.h  --  Declaration of the class Rectangle (derived from Shape)
// ----------------------------------------------------------------------------
// A rectangle is stored as an array of 4 vertices (Point2D) in dynamic memory.
// Because the class owns dynamic memory, it needs the "rule of three":
// destructor + copy constructor + assignment operator.
// ============================================================================

#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <ostream>
#include <string>
#include "Shape.h"
#include "Point2D.h"

class Rectangle : public Shape {
private:
    // Validates that 4 vertices (given in order around the figure) are a valid
    // rectangle: opposite sides must have the same length.
    static bool check(Point2D* vertices);

protected:
    // 'protected' (not private) so that Square can reach the vertices.
    Point2D* vs;                       // dynamic array of the 4 vertices

public:
    // Public so the printing operators (also Square's) can use it.
    static int const N_VERTICES = 4;   // a rectangle always has 4 vertices

    Rectangle();                                          // default unit rectangle
    Rectangle(std::string color, Point2D* vertices);      // colour + 4 vertices
    Rectangle(const Rectangle& r);                        // copy constructor (deep copy)
    ~Rectangle() override;                                // frees the vertex array

    Point2D get_vertex(int ind) const;                    // returns vertex number ind (0..3)
    Point2D operator[](int ind) const;                    // same, with [] syntax
    virtual void set_vertices(Point2D* vertices);         // replaces the 4 vertices
    Rectangle& operator=(const Rectangle& r);             // assignment (deep copy)

    // Overrides of Shape's pure virtual methods.
    double area() const override;
    double perimeter() const override;
    void translate(double x, double y) override;
    void print() override;

    friend std::ostream& operator<<(std::ostream &out, const Rectangle &r);
};

#endif // RECTANGLE_H
