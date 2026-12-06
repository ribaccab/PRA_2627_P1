// ============================================================================
// Circle.cpp  --  Implementation of Circle
// ============================================================================

#include <cmath>        // pow()
#include <iostream>     // std::cout in print()
#include <stdexcept>    // std::invalid_argument
#include "Circle.h"

// Value of pi that the assignment tells us to use.
static const double PI = 3.141592;

// Default constructor. Shape() is called automatically (red);
// centre = (0,0) by Point2D's default constructor; radius = 1.
Circle::Circle() : Shape(), center(Point2D(0.0, 0.0)), radius(1.0) {}

// Constructor with parameters. First Shape(color) builds the base part.
Circle::Circle(std::string color, Point2D center, double radius)
    : Shape(color), center(center) {
    // Reuse the setter so the "no negative radius" check lives in one place.
    set_radius(radius);
}

// Returns a copy of the centre.
Point2D Circle::get_center() const {
    return center;
}

// Replaces the centre.
void Circle::set_center(Point2D p) {
    center = p;
}

// Returns the radius.
double Circle::get_radius() const {
    return radius;
}

// Changes the radius, rejecting negative values.
void Circle::set_radius(double r) {
    if (r < 0) {
        throw std::invalid_argument("Radius cannot be negative");
    }
    radius = r;
}

// Area = pi * r^2
double Circle::area() const {
    return PI * std::pow(radius, 2);
}

// Perimeter (circumference) = 2 * pi * r
double Circle::perimeter() const {
    return 2 * PI * radius;
}

// Translation: only the centre moves; the radius stays the same.
void Circle::translate(double x, double y) {
    center.x += x;
    center.y += y;
}

// print(): reuse operator<< so the output format is defined in one place.
void Circle::print() {
    std::cout << *this << std::endl;   // *this = the current Circle object
}

// Printing operator.
std::ostream& operator<<(std::ostream &out, const Circle &c) {
    out << "Circle: color = " << c.color
        << ", center = " << c.center
        << ", radius = " << c.radius;
    return out;
}
