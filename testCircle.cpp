// ============================================================================
// testCircle.cpp  --  Test program for Circle
// ============================================================================

#include <iostream>
#include <stdexcept>
#include "Circle.h"

int main() {
    Circle c1;   // default circle
    std::cout << "Default: " << c1 << std::endl;

    Circle c2("blue", Point2D(2.0, 3.0), 4.0);
    c2.print();   // print() uses operator<<

    std::cout << "Area c2 = " << c2.area() << std::endl;            // pi*16
    std::cout << "Perimeter c2 = " << c2.perimeter() << std::endl;  // 2*pi*4

    c2.translate(1.0, -1.0);
    std::cout << "After translate(1,-1): " << c2 << std::endl;

    c2.set_color("green");
    c2.set_radius(1.5);
    c2.set_center(Point2D(0, 0));
    std::cout << "After setters: " << c2 << std::endl;
    std::cout << "get_center = " << c2.get_center()
              << ", get_radius = " << c2.get_radius()
              << ", get_color = " << c2.get_color() << std::endl;

    // Error cases.
    try {
        c2.set_radius(-3);
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }
    try {
        Circle bad("purple", Point2D(), 1.0);   // invalid colour
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught: " << e.what() << std::endl;
    }

    return 0;
}
