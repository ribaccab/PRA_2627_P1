// ============================================================================
// Square.h  --  Declaration of Square (derived from Rectangle)
// ----------------------------------------------------------------------------
// A square is a rectangle whose 4 sides are equal. It adds NO new attributes:
// it only adds a stricter validation.
// ============================================================================

#ifndef SQUARE_H
#define SQUARE_H

#include <ostream>
#include <string>
#include "Rectangle.h"

class Square : public Rectangle {
private:
    // Hides Rectangle::check. True if the 4 sides have equal length.
    static bool check(Point2D* vertices);

public:
    Square();                                        // default unit square
    Square(std::string color, Point2D* vertices);    // validated square

    // Replaces the vertices, validating that they form a SQUARE.
    void set_vertices(Point2D* vertices) override;

    // print() is inherited from Rectangle, but it would print "Rectangle:",
    // so we override it to use the Square printing operator.
    void print() override;

    friend std::ostream& operator<<(std::ostream &out, const Square &square);
};

#endif // SQUARE_H
