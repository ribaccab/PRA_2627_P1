// ============================================================================
// testPoint2D.cpp  --  Test program for Point2D
// ============================================================================

#include <iostream>
#include "Point2D.h"

int main() {
    Point2D origin;          // default constructor -> (0,0)
    Point2D a(3.0, 4.0);     // point (3,4)
    Point2D b(3.0, 4.0);     // another point with the same coordinates
    Point2D c(-1.5, 2.0);

    std::cout << "origin = " << origin << std::endl;
    std::cout << "a = " << a << ", b = " << b << ", c = " << c << std::endl;

    // Distance (3,4) to (0,0) must be 5 (3-4-5 triangle).
    std::cout << "distance(origin, a) = " << Point2D::distance(origin, a) << std::endl;
    std::cout << "distance(a, c) = " << Point2D::distance(a, c) << std::endl;

    // Comparison operators.
    std::cout << "a == b ? " << (a == b ? "true" : "false") << std::endl;
    std::cout << "a != c ? " << (a != c ? "true" : "false") << std::endl;
    std::cout << "a == c ? " << (a == c ? "true" : "false") << std::endl;

    return 0;
}
