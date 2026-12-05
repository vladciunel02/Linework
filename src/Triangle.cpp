//
// Created by vlad on 12/06/26.
//
#include "Triangle.h"
#include "Point.h"
#include "internal/JsonHelper.h"
#include <cmath>
Triangle::Triangle(const Style &style, const Point &position, double width, double height)
    : Shape(style, position, width, height) {
        validateSize(width, height);
    }

bool Triangle::containsPoint(const Point &point, [[maybe_unused]] double tolerance) const {
    double x = point.getX();
    double y = point.getY();
    double top = getPosition().getY();
    double bottom = top + getHeight();
    double centerX = getPosition().getX() + getWidth() / 2;

    // deasupra varfului sau sub baza
    if (y < top || y > bottom) {
        return false;
    }

    // la inaltimea y, triunghiul e o felie orizontala centrata pe centerX,
    // de latime 0 la varf si getWidth() la baza
    double halfWidthAtY = (getWidth() / 2) * (y - top) / getHeight();
    double left = centerX - halfWidthAtY;
    double right = centerX + halfWidthAtY;
    return x >= left && x <= right;
}

std::unique_ptr<Shape> Triangle::clone() const{
    return std::make_unique<Triangle>(*this);
}

double Triangle::area() const {
    return (getWidth() * getHeight()) / 2;
}

double Triangle::perimeter() const {
    double base = getWidth();
    double side = std::sqrt((getWidth() / 2) * (getWidth() / 2) + getHeight() * getHeight());
    double perm = base + 2 * side;
    return perm;
}

std::unique_ptr<Triangle> Triangle::fromJson(const nlohmann::json &json) {
    return readBoxShape<Triangle>(json);
}

void Triangle::writeSvgAttributes(std::ostream& os) const{
    double x1 = getPosition().getX() + getWidth() / 2;
    double y1 = getPosition().getY();
    double x2 = getPosition().getX();
    double y2 = getPosition().getY() + getHeight();
    double x3 = getPosition().getX() + getWidth();
    double y3 = getPosition().getY() + getHeight();
    os << "polygon points=\"" << x1 << "," << y1 << " " << x2 << "," << y2 << " " << x3 << "," << y3 << "\"";
}