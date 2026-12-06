// ============================================================================
// Rectangle.cpp  --  Implementation of Rectangle
// ============================================================================

#include <cmath>       // std::fabs
#include <iostream>
#include <stdexcept>
#include "Rectangle.h"

// Two distances are considered equal if they differ by less than EPS.
// (Comparing doubles with == is dangerous because of rounding errors.)
static const double EPS = 1e-9;

// check(): vertices v0,v1,v2,v3 are given in order around the rectangle, so
// the opposite sides are v0-v1 with v2-v3, and v1-v2 with v3-v0.
bool Rectangle::check(Point2D* vertices) {
    double d01 = Point2D::distance(vertices[0], vertices[1]);
    double d23 = Point2D::distance(vertices[2], vertices[3]);
    double d12 = Point2D::distance(vertices[1], vertices[2]);
    double d30 = Point2D::distance(vertices[3], vertices[0]);
    return std::fabs(d01 - d23) < EPS && std::fabs(d12 - d30) < EPS;
}

// Default constructor: red unit square-shaped rectangle (0,0),(1,0),(1,1),(0,1).
Rectangle::Rectangle() : Shape() {
    vs = new Point2D[N_VERTICES];     // reserve the 4 points
    vs[0] = Point2D(0.0, 0.0);
    vs[1] = Point2D(1.0, 0.0);
    vs[2] = Point2D(1.0, 1.0);
    vs[3] = Point2D(0.0, 1.0);
}

// Constructor with colour and vertices.
Rectangle::Rectangle(std::string color, Point2D* vertices) : Shape(color) {
    if (!check(vertices)) {
        throw std::invalid_argument("The vertices do not form a rectangle");
    }
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {   // copy the values (not the pointer!)
        vs[i] = vertices[i];
    }
}

// Copy constructor: makes a DEEP copy (own vertex array), otherwise two
// rectangles would share the same array and delete[] it twice.
Rectangle::Rectangle(const Rectangle& r) : Shape(r.color) {
    vs = new Point2D[N_VERTICES];
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = r.vs[i];
    }
}

// Destructor: release the vertex array.
Rectangle::~Rectangle() {
    delete[] vs;
}

// Returns vertex ind, checking the index.
Point2D Rectangle::get_vertex(int ind) const {
    if (ind < 0 || ind >= N_VERTICES) {
        throw std::out_of_range("Vertex index out of range");
    }
    return vs[ind];
}

// operator[] is just another way to call get_vertex().
Point2D Rectangle::operator[](int ind) const {
    return get_vertex(ind);
}

// Replaces the vertices after validating them.
void Rectangle::set_vertices(Point2D* vertices) {
    if (!check(vertices)) {
        throw std::invalid_argument("The vertices do not form a rectangle");
    }
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i] = vertices[i];
    }
}

// Assignment operator: a = b;
Rectangle& Rectangle::operator=(const Rectangle& r) {
    if (this != &r) {              // protect against self-assignment (a = a)
        color = r.color;           // copy the base-class attribute
        for (int i = 0; i < N_VERTICES; i++) {
            vs[i] = r.vs[i];       // our array already exists: just copy values
        }
    }
    return *this;                  // allows chained assignments a = b = c
}

// Area = base * height = |v0v1| * |v1v2|
double Rectangle::area() const {
    return Point2D::distance(vs[0], vs[1]) * Point2D::distance(vs[1], vs[2]);
}

// Perimeter = 2 * (base + height)
double Rectangle::perimeter() const {
    return 2 * (Point2D::distance(vs[0], vs[1]) + Point2D::distance(vs[1], vs[2]));
}

// Translation: move every vertex.
void Rectangle::translate(double x, double y) {
    for (int i = 0; i < N_VERTICES; i++) {
        vs[i].x += x;
        vs[i].y += y;
    }
}

// print(): reuse operator<<.
void Rectangle::print() {
    std::cout << *this << std::endl;
}

// Printing operator: colour and the 4 vertices.
std::ostream& operator<<(std::ostream &out, const Rectangle &r) {
    out << "Rectangle: color = " << r.color << ", vertices = ";
    for (int i = 0; i < Rectangle::N_VERTICES; i++) {
        out << r.vs[i];
        if (i < Rectangle::N_VERTICES - 1) {
            out << " ";
        }
    }
    return out;
}
