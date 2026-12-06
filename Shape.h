// ============================================================================
// Shape.h  --  Abstract base class for every 2D figure
// ----------------------------------------------------------------------------
// Shape cannot be instantiated (it has pure virtual methods). It defines the
// common interface (area, perimeter, translate, print) and the common
// attribute (color). Circle and Rectangle derive from it.
// ============================================================================

#ifndef SHAPE_H
#define SHAPE_H

#include <string>      // std::string
#include "Point2D.h"   // requested by the assignment (figures use points)

class Shape {
protected:
    // "protected": visible inside Shape and inside the classes derived from it,
    // but hidden from the rest of the program.
    std::string color;   // must be "red", "green" or "blue"

public:
    Shape();                         // creates a RED figure
    Shape(std::string color);        // creates a figure of the given color
    virtual ~Shape() = default;      // virtual destructor: lets us delete a derived
                                     // object through a Shape* safely

    std::string get_color() const;   // returns the color
    void set_color(std::string c);   // changes the color (checks it is valid)

    // Pure virtual methods ("= 0"): every concrete figure MUST implement them.
    virtual double area() const = 0;                    // area of the figure
    virtual double perimeter() const = 0;               // perimeter of the figure
    virtual void translate(double x, double y) = 0;     // move the figure by (x,y)
    virtual void print() = 0;                           // print its information
};

#endif // SHAPE_H
