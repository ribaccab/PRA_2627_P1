// ============================================================================
// Square.cpp  --  Implementation of Square
// ============================================================================

#include <cmath>
#include <iostream>
#include <stdexcept>
#include "Square.h"

// Tolerance for comparing distances stored as doubles.
static const double EPS = 1e-9;

// check(): the four sides (v0-v1, v1-v2, v2-v3, v3-v0) must be equal.
bool Square::check(Point2D* vertices) {
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    return std::fabs(d01 - d12) < EPS &&
           std::fabs(d12 - d23) < EPS &&
           std::fabs(d23 - d30) < EPS;
}

// Default constructor: Rectangle() already builds the unit square.
Square::Square() : Rectangle() {}

// Constructor with parameters: Rectangle's constructor builds the object
// (it checks it is a rectangle), then we check it is also a square.
Square::Square(std::string color, Point2D* vertices) : Rectangle(color, vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("The vertices do not form a square");
    }
}

// Replace the vertices: first the square check, then reuse Rectangle's code.
void Square::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("The vertices do not form a square");
    }
    Rectangle::set_vertices(vertices);   // explicitly call the base version
}

// print(): uses the Square printing operator.
void Square::print() {
    std::cout << *this << std::endl;
}

// Printing operator: colour and vertices (same layout as Rectangle's).
std::ostream& operator<<(std::ostream &out, const Square &square) {
    out << "Square: color = " << square.get_color() << ", vertices = ";
    for (int i = 0; i < Rectangle::N_VERTICES; i++) {
        out << square[i];
        if (i < Rectangle::N_VERTICES - 1) {
            out << " ";
        }
    }
    return out;
}
