// ============================================================================
// Point2D.h  --  Declaration of a 2D point in the Cartesian plane
// ============================================================================

#ifndef POINT2D_H
#define POINT2D_H

#include <ostream>   // std::ostream for the printing operator

class Point2D {
public:
    double x;   // X coordinate (public so other classes can use it directly)
    double y;   // Y coordinate

    // Constructor with default values: Point2D() is the origin (0,0).
    Point2D(double x = 0.0, double y = 0.0);

    // Static method: belongs to the class, not to an object. It is called as
    // Point2D::distance(a, b). Returns the Euclidean distance between a and b:
    //     d = sqrt( (a.x - b.x)^2 + (a.y - b.y)^2 )
    static double distance(const Point2D &a, const Point2D &b);

    // Global (non-member) comparison operators: two points are equal when both
    // coordinates are equal.
    friend bool operator==(const Point2D &a, const Point2D &b);
    friend bool operator!=(const Point2D &a, const Point2D &b);

    // Global printing operator: lets us write  std::cout << point;
    friend std::ostream& operator<<(std::ostream &out, const Point2D &p);
};

#endif // POINT2D_H
