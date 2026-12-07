//
// Created by vlad on 12/08/26.
//
#include "Diamond.h"
#include "Point.h"
#include "internal/JsonHelper.h"
#include <cmath>

Diamond::Diamond(const Style &style, const Point &position, double width, double height)
    : Shape(style, position, width, height) {
        validateSize(width, height);
    }

bool Diamond::containsPoint(const Point &point, [[maybe_unused]] double tolerance) const {
    double halfWidth = getWidth() / 2;
    double halfHeight = getHeight() / 2;
    double centerX = getPosition().getX() + halfWidth;
    double centerY = getPosition().getY() + halfHeight;

    // distanta fata de centru, normalizata la "raza" rombului pe fiecare axa
    double dx = std::abs(point.getX() - centerX) / halfWidth;
    double dy = std::abs(point.getY() - centerY) / halfHeight;

    // rombul unitate: |x| + |y| <= 1
    return dx + dy <= 1;
}

std::unique_ptr<Shape> Diamond::clone() const{
    return std::make_unique<Diamond>(*this);
}
std::unique_ptr<Diamond> Diamond::fromJson(const nlohmann::json &json) {
    return readBoxShape<Diamond>(json);
}

double Diamond::area() const {
    return (getWidth() * getHeight()) / 2;
}

double Diamond::perimeter() const {
    double side = std::sqrt((getWidth() / 2) * (getWidth() / 2) + (getHeight() / 2) * (getHeight() / 2));
    return 4 * side;
}

void Diamond::writeSvgAttributes(std::ostream& os) const{
    double x1 = getPosition().getX() + getWidth() / 2;
    double y1 = getPosition().getY();
    double x2 = getPosition().getX() + getWidth();
    double y2 = getPosition().getY() + getHeight() / 2;
    double x3 = getPosition().getX() + getWidth() / 2;
    double y3 = getPosition().getY() + getHeight();
    double x4 = getPosition().getX();
    double y4 = getPosition().getY() + getHeight() / 2;
    os << "polygon points=\"" << x1 << "," << y1 << " " << x2 << "," << y2 << " " << x3 << "," << y3 << " " << x4 << "," << y4 << "\"";
} 