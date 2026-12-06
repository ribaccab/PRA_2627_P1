// ============================================================================
// Point2D.cpp  --  Implementation of Point2D
// ============================================================================

#include <cmath>        // sqrt() and pow()
#include "Point2D.h"

// Constructor: copy the parameters into the attributes.
Point2D::Point2D(double x, double y) {
    this->x = x;
    this->y = y;
}

// Euclidean distance between two points.
double Point2D::distance(const Point2D &a, const Point2D &b) {
    // pow(v, 2) = v squared; sqrt() = square root.
    return std::sqrt(std::pow(a.x - b.x, 2) + std::pow(a.y - b.y, 2));
}

// Equality: same x and same y.
bool operator==(const Point2D &a, const Point2D &b) {
    return a.x == b.x && a.y == b.y;
}

// Inequality: just the opposite of ==.
bool operator!=(const Point2D &a, const Point2D &b) {
    return !(a == b);
}

// Printing: writes the point as (x,y) into the output stream.
std::ostream& operator<<(std::ostream &out, const Point2D &p) {
    out << "(" << p.x << "," << p.y << ")";
    return out;   // returned so we can chain:  cout << a << b;
}
