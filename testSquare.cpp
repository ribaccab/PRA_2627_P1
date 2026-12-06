// ============================================================================
// testSquare.cpp  --  Test program for Square
// ============================================================================

#include <iostream>
#include <stdexcept>
#include "Square.h"

int main() {
    Square s1;   // default square
    std::cout << "Default: " << s1 << std::endl;

    // A 3 x 3 square.
    Point2D v[4] = { Point2D(0, 0), Point2D(3, 0), Point2D(3, 3), Point2D(0, 3) };
    Square s2("blue", v);
    s2.print();
    std::cout << "Area = " << s2.area() << " (expected 9)" << std::endl;
    std::cout << "Perimeter = " << s2.perimeter() << " (expected 12)" << std::endl;

    s2.translate(2, 2);
    std::cout << "After translate(2,2): " << s2 << std::endl;

    // set_vertices with a valid square.
    Point2D w[4] = { Point2D(0, 0), Point2D(1, 0), Point2D(1, 1), Point2D(0, 1) };
    s2.set_vertices(w);
    std::cout << "After set_vertices: " << s2 << std::endl;

    // A rectangle that is NOT a square must be rejected.
    Point2D rect[4] = { Point2D(0, 0), Point2D(4, 0), Point2D(4, 2), Point2D(0, 2) };
    try {
        Square bad("red", rect);
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }
    try {
        s2.set_vertices(rect);
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    return 0;
}
