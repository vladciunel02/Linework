#undef NDEBUG
#include <cassert>
#include <sstream>
#include <stdexcept>
#include "Exceptions.h"

#include "shape_test.h"
#include "Rectangle.h"
#include "Ellipse.h"
#include "Line.h"

namespace {
    // stilul nu contează pentru testele astea, doar trebuie să existe unul valid
    Style makeStyle() {
        return Style{Color{"#FF0000"}, Color{"#000000"}, 1.0};
    }
}

void testRectangleContainsPoint() {
    const Rectangle r{makeStyle(), Point{100, 50}, 200, 80};
    assert(r.containsPoint(Point{150, 90}, 0.0) && "point inside rectangle");
    assert(!r.containsPoint(Point{350, 90}, 0.0) && "point right of rectangle");
    assert(r.containsPoint(Point{300, 130}, 0.0) && "bottom-right corner counts as inside");
}

void testEllipseContainsPoint() {
    const Ellipse e{makeStyle(), Point{0, 0}, 100, 100};
    assert(e.containsPoint(Point{50, 50}, 0.0) && "center inside ellipse");
    assert(e.containsPoint(Point{100, 50}, 0.0) && "point on the edge inside ellipse");
    assert(!e.containsPoint(Point{2, 2}, 0.0) && "bounding box corner outside ellipse");
}

void testShapeMove() {
    Rectangle r{makeStyle(), Point{0, 0}, 10, 10};

    r.moveBy(100, 0);
    assert(!r.containsPoint(Point{5, 5}, 0.0) && "old area is empty after moveBy");
    assert(r.containsPoint(Point{105, 5}, 0.0) && "shape is at the new place after moveBy");

    r.moveTo(Point{-50, -50});
    assert(r.containsPoint(Point{-45, -45}, 0.0) && "moveTo puts the shape at the given position");
}

void testShapePrint() {
    const Rectangle r{makeStyle(), Point{0, 0}, 10, 10};
    const Ellipse e{makeStyle(), Point{0, 0}, 10, 10};

    // prin referinta la Shape, ca să verificam că apelul virtual alege tipul real
    const Shape& s1 = r;
    const Shape& s2 = e;

    std::ostringstream out1;
    out1 << s1;
    assert(out1.str().find("Rectangle") == 0 && "Rectangle prints its own type");

    std::ostringstream out2;
    out2 << s2;
    assert(out2.str().find("Ellipse") == 0 && "Ellipse prints its own type");
}

void testShapeInvalidDimensions() {
    bool threw = false;
    try {
        const Rectangle r{makeStyle(), Point{0, 0}, 0, 10};
        (void) r;
    } catch (const InvalidValueException&) {
        threw = true;
    }
    assert(threw && "zero width must be rejected");

    threw = false;
    try {
        const Ellipse e{makeStyle(), Point{0, 0}, 10, -5};
        (void) e;
    } catch (const InvalidValueException&) {
        threw = true;
    }
    assert(threw && "negative height must be rejected");
}

void testLine() {
    // linia urca: de la coltul stanga-jos (0, 50) la coltul dreapta-sus (100, 0), grosime 1
    const Line rising{makeStyle(), Point{0, 0}, 100, 50, Line::Diagonal::BottomLeftToTopRight};
    assert(rising.containsPoint(Point{50, 25}, 0.0) && "the middle of the line is on it");
    assert(!rising.containsPoint(Point{50, 40}, 0.0) && "a point inside the box but away from the line is not on it");
    assert(!rising.containsPoint(Point{200, -50}, 0.0) && "a point on the extension of the line is not on it");
    assert(rising.area() == 0.0 && "a line has no area");

    // aceeasi cutie, cealalta diagonala
    const Line falling{makeStyle(), Point{0, 0}, 100, 50, Line::Diagonal::TopLeftToBottomRight};
    assert(falling.containsPoint(Point{50, 25}, 0.0) && "both diagonals cross the middle of the box");
    assert(!falling.containsPoint(Point{10, 45}, 0.0) && "a point on the other diagonal is not on this line");

    // linie orizontala: inaltimea 0 e permisa
    const Line horizontal{makeStyle(), Point{0, 10}, 30, 0, Line::Diagonal::TopLeftToBottomRight};
    assert(horizontal.perimeter() == 30.0 && "the length of a horizontal line is its width");
    assert(!horizontal.containsPoint(Point{15, 13}, 0.0) && "3 units away is too far without tolerance");
    assert(horizontal.containsPoint(Point{15, 13}, 5.0) && "the tolerance makes nearby clicks count");

    bool threw = false;
    try {
        const Line point{makeStyle(), Point{0, 0}, 0, 0, Line::Diagonal::TopLeftToBottomRight};
        (void) point;
    } catch (const InvalidValueException&) {
        threw = true;
    }
    assert(threw && "a line with both dimensions 0 is rejected");

    Line editable{makeStyle(), Point{0, 0}, 100, 50, Line::Diagonal::TopLeftToBottomRight};
    threw = false;
    try {
        editable.setFillColor(Color{"#00FF00"});
    } catch (const InvalidOperationException&) {
        threw = true;
    }
    assert(threw && "a line has no fill, so changing it is refused");
}