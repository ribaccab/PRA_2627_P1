// ============================================================================
// Shape.cpp  --  Implementation of the NON-virtual methods of Shape
// ============================================================================

#include <stdexcept>   // std::invalid_argument
#include "Shape.h"

// Default constructor: red figure.
Shape::Shape() {
    color = "red";
}

// Constructor with color. We reuse set_color() so the color is validated
// in only one place (invalid color -> exception).
Shape::Shape(std::string color) {
    set_color(color);
}

// Getter of the color.
std::string Shape::get_color() const {
    return color;
}

// Setter of the color: only "red", "green" or "blue" are accepted.
void Shape::set_color(std::string c) {
    if (c != "red" && c != "green" && c != "blue") {
        throw std::invalid_argument("Invalid color: " + c);
    }
    color = c;
}
