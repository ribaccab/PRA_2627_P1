// ============================================================================
// testRectangle.cpp  --  Test program for Rectangle
// ============================================================================

#include <iostream>
#include <stdexcept>
#include "Rectangle.h"

int main() {
    Rectangle r1;   // default rectangle
    std::cout << "Default: " << r1 << std::endl;

    // A 4 x 2 rectangle.
    Point2D v[4] = { Point2D(0, 0), Point2D(4, 0), Point2D(4, 2), Point2D(0, 2) };
    Rectangle r2("green", v);
    r2.print();
    std::cout << "Area = " << r2.area() << " (expected 8)" << std::endl;
    std::cout << "Perimeter = " << r2.perimeter() << " (expected 12)" << std::endl;

    // Access to vertices.
    std::cout << "get_vertex(2) = " << r2.get_vertex(2)
              << ", r2[3] = " << r2[3] << std::endl;

    // Translation.
    r2.translate(10, 10);
    std::cout << "After translate(10,10): " << r2 << std::endl;

    // Copy constructor and assignment: copies must be independent.
    Rectangle r3(r2);          // copy constructor
    r3.translate(1, 1);
    std::cout << "r2 (unchanged): " << r2 << std::endl;
    std::cout << "r3 (moved):     " << r3 << std::endl;
    r1 = r3;                   // assignment operator
    std::cout << "r1 = r3:        " << r1 << std::endl;

    // set_vertices with a new valid rectangle.
    Point2D w[4] = { Point2D(0, 0), Point2D(1, 0), Point2D(1, 3), Point2D(0, 3) };
    r1.set_vertices(w);
    std::cout << "After set_vertices: " << r1 << std::endl;

    // Error cases.
    Point2D bad[4] = { Point2D(0, 0), Point2D(4, 0), Point2D(5, 5), Point2D(0, 2) };
    try {
        Rectangle r4("red", bad);
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }
    try {
        r2.get_vertex(7);
    } catch (const std::out_of_range& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    return 0;
}
