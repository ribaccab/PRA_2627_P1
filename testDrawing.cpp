// ============================================================================
// testDrawing.cpp  --  Test program for Drawing
// ============================================================================

#include <iostream>
#include "Drawing.h"

int main() {
    Drawing drawing;

    // Create figures in dynamic memory (the Drawing does not delete them).
    Circle* c1 = new Circle("red", Point2D(0, 0), 1.0);
    Circle* c2 = new Circle("blue", Point2D(5, 5), 2.0);

    Point2D sv[4] = { Point2D(0, 0), Point2D(2, 0), Point2D(2, 2), Point2D(0, 2) };
    Square* sq = new Square("green", sv);

    Point2D rv[4] = { Point2D(0, 0), Point2D(4, 0), Point2D(4, 1), Point2D(0, 1) };
    Rectangle* rect = new Rectangle("red", rv);

    // The last element added at the back is the farthest; add_front goes on top.
    drawing.add_back(c1);
    drawing.add_back(sq);
    drawing.add_back(rect);
    drawing.add_front(c2);      // c2 ends up first = in front

    std::cout << "--- Initial drawing (front to back) ---" << std::endl;
    drawing.print_all();

    std::cout << "\nTotal area of circles = " << drawing.get_area_all_circles()
              << " (expected pi*1 + pi*4 = " << 3.141592 * 5 << ")" << std::endl;

    drawing.move_squares(10, 10);
    std::cout << "\n--- After move_squares(10,10) (only the square moves) ---" << std::endl;
    drawing.print_all();

    // Free the figures (we created them, so we must delete them).
    delete c1;
    delete c2;
    delete sq;
    delete rect;

    return 0;
}
