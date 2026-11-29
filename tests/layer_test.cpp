#undef NDEBUG
#include <cassert>
#include <memory>
#include <sstream>
#include <stdexcept>
#include "Exceptions.h"

#include "layer_test.h"
#include "Layer.h"
#include "Rectangle.h"
#include "Ellipse.h"

namespace {
    Style makeStyle() {
        return Style{Color{"#FF0000"}, Color{"#000000"}, 1.0};
    }

    // un dreptunghi mare (0,0)-(100,100) si unul mic (40,40)-(60,60), adaugat dupa, deci deasupra
    Layer makeOverlappingLayer() {
        Layer layer{"Fundal"};
        layer.addShape(std::make_unique<Rectangle>(makeStyle(), Point{0, 0}, 100, 100));
        layer.addShape(std::make_unique<Rectangle>(makeStyle(), Point{40, 40}, 20, 20));
        return layer;
    }
}

void testLayerTopmostShape() {
    Layer layer = makeOverlappingLayer();

    const Shape* big = layer.getShapeUnderCursor(Point{10, 10}, 0.0);
    const Shape* top = layer.getShapeUnderCursor(Point{50, 50}, 0.0);
    const Shape* none = layer.getShapeUnderCursor(Point{500, 500}, 0.0);

    assert(big != nullptr && "click on the big rectangle finds it");
    assert(top != nullptr && top != big && "click on the overlap finds the shape on top");
    assert(none == nullptr && "click on empty canvas finds nothing");
}

void testLayerReorder() {
    Layer layer = makeOverlappingLayer();
    const Shape* big = layer.getShapeUnderCursor(Point{10, 10}, 0.0);
    const Shape* small = layer.getShapeUnderCursor(Point{50, 50}, 0.0);

    layer.bringToFront(big);
    const Shape* afterFront = layer.getShapeUnderCursor(Point{50, 50}, 0.0);
    assert(afterFront == big && "bringToFront puts the big rectangle on top");

    layer.sendToBack(big);
    const Shape* afterBack = layer.getShapeUnderCursor(Point{50, 50}, 0.0);
    assert(afterBack == small && "sendToBack puts it back under the small one");

    // o forma de pe alt layer nu poate fi mutata in ordinea layer-ului asta
    Layer other = makeOverlappingLayer();
    const Shape* foreign = other.getShapeUnderCursor(Point{10, 10}, 0.0);
    bool threw = false;
    try {
        layer.bringToFront(foreign);
    } catch (const NotFoundException&) {
        threw = true;
    }
    assert(threw && "bringToFront rejects a shape from another layer");
}

void testLayerCopyIsDeep() {
    Layer original = makeOverlappingLayer();
    Layer copy{original};

    const Shape* inOriginal = original.getShapeUnderCursor(Point{10, 10}, 0.0);
    Shape* inCopy = copy.getShapeUnderCursor(Point{10, 10}, 0.0);   // nu e const: il mutam mai jos
    assert(inCopy != nullptr && "the copy has the shapes too");
    assert(inCopy != inOriginal && "the copy owns new shapes, not the same pointers");

    inCopy->moveBy(1000, 0);
    const Shape* stillInOriginal = original.getShapeUnderCursor(Point{10, 10}, 0.0);
    assert(stillInOriginal == inOriginal && "moving a shape in the copy leaves the original alone");
}

void testLayerAssignmentIsDeep() {
    Layer original = makeOverlappingLayer();

    Layer target{"Detalii"};
    target.addShape(std::make_unique<Ellipse>(makeStyle(), Point{300, 300}, 50, 50));

    target = original;
    assert(target.getName() == "Fundal" && "assignment copies the name");

    // verificam ca ellipse-ul vechi a fost eliminat
    const Shape* oldEllipse = target.getShapeUnderCursor(Point{325, 325}, 0.0);
    assert(oldEllipse == nullptr && "assignment drops the old shapes");

    const Shape* inTarget = target.getShapeUnderCursor(Point{10, 10}, 0.0);
    const Shape* inOriginal = original.getShapeUnderCursor(Point{10, 10}, 0.0);
    assert(inTarget != nullptr && inTarget != inOriginal && "assignment clones the shapes");

    // atribuire catre sine, printr-o referinta, ca sa nu avertizeze compilatorul
    Layer& alias = original;
    original = alias;
    const Shape* afterSelf = original.getShapeUnderCursor(Point{10, 10}, 0.0);
    assert(afterSelf != nullptr && "self-assignment keeps the shapes");
}

void testLayerNames() {
    Layer layer{"Fundal"};
    layer.rename("Cer");
    assert(layer.getName() == "Cer" && "rename changes the name");

    bool threw = false;
    try {
        layer.rename("   ");
    } catch (const InvalidValueException&) {
        threw = true;
    }
    assert(threw && "rename rejects a blank name");
    assert(layer.getName() == "Cer" && "a failed rename keeps the old name");

    threw = false;
    try {
        const Layer bad{""};
        (void) bad;
    } catch (const InvalidValueException&) {
        threw = true;
    }
    assert(threw && "the constructor rejects an empty name");
}

void testLayerPrint() {
    const Layer layer = makeOverlappingLayer();
    std::ostringstream out;
    out << layer;
    const std::string text = out.str();
    assert(text.find("Layer: Fundal") == 0 && "layer prints its name first");
    assert(text.find("Rectangle") != std::string::npos && "layer prints its shapes");
}