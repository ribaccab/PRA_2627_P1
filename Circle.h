// ============================================================================
// Circle.h  --  Declaration of the class Circle (derived from Shape)
// ============================================================================

#ifndef CIRCLE_H
#define CIRCLE_H

#include <ostream>
#include <string>
#include "Shape.h"
#include "Point2D.h"

// "public Shape": a Circle IS A Shape.
class Circle : public Shape {
private:
    Point2D center;   // centre of the circle
    double radius;    // radius (never negative)

public:
    Circle();                                                  // colour red, centre (0,0), radius 1
    Circle(std::string color, Point2D center, double radius);  // custom circle (radius >= 0)

    Point2D get_center() const;        // returns the centre
    void set_center(Point2D p);        // moves the centre to p
    double get_radius() const;         // returns the radius
    void set_radius(double r);         // changes the radius (negative -> exception)

    // Implementation of the pure virtual methods inherited from Shape.
    // "override" makes the compiler check the signature matches Shape's.
    double area() const override;
    double perimeter() const override;
    void translate(double x, double y) override;
    void print() override;

    // Printing operator, e.g.  std::cout << circle;
    friend std::ostream& operator<<(std::ostream &out, const Circle &c);
};

#endif // CIRCLE_H
