//
// Created by vlad on 11/28/26.
//
#include "Line.h"
#include <stdexcept>
#include "internal/JsonHelper.h"
#include "internal/ColorHelper.h"
#include "Exceptions.h"
namespace{
    Line::Diagonal diagonalFromString(const std::string& directionStr) {
        if (directionStr == "TopLeftToBottomRight") {
            return Line::Diagonal::TopLeftToBottomRight;
        } else if (directionStr == "BottomLeftToTopRight") {
            return Line::Diagonal::BottomLeftToTopRight;
        } else {
            throw InvalidValueException("Invalid line direction: " + directionStr);
        }
    }
    std::string diagonalToString(Line::Diagonal direction) {
        switch (direction) {
            case Line::Diagonal::TopLeftToBottomRight:
                return "TopLeftToBottomRight";
            case Line::Diagonal::BottomLeftToTopRight:
                return "BottomLeftToTopRight";
            default:
                throw InvalidValueException("Invalid line direction");
        }
    }
}
Line::Line(const Style &style, const Point &position, double width, double height, Diagonal direction)
    : Shape(style, position, width, height), lineDirection(direction) {
        Line::validateSize(width, height);
    }

std::unique_ptr<Shape> Line::clone() const{
    return std::make_unique<Line>(*this);
}
double Line::area() const {
    return 0.0;
}
double Line::perimeter() const {
    return std::sqrt(getWidth() * getWidth() + getHeight() * getHeight());
}
std::unique_ptr<Line> Line::fromJson(const nlohmann::json &json) {
    const Style style = readStyle(json.at("style"));
    const Point position = readPoint(json.at("position"));
    const double width = json.at("width").get<double>();
    const double height = json.at("height").get<double>();
    const std::string directionStr = json.at("direction").get<std::string>();
    const Diagonal direction = diagonalFromString(directionStr);
    return std::make_unique<Line>(style, position, width, height, direction);

}
void Line::validateSize(double newWidth, double newHeight) const{
    if(newWidth == 0 && newHeight == 0) {
        throw InvalidValueException("A line needs at least one non-zero dimension");
    }
}
bool Line::containsPoint(const Point &point, double tolerance) const{
    double pointX = point.getX();
    double pointY = point.getY();
    const double leftTopX = getPosition().getX();
    const double leftTopY = getPosition().getY();
    const double rightBottomX = leftTopX + getWidth();
    const double rightBottomY = leftTopY + getHeight();
    const double margin = getStyle().getStrokeWidth() / 2 + tolerance;
    if(pointX + margin < leftTopX || pointX - margin > rightBottomX ||
       pointY + margin < leftTopY || pointY - margin > rightBottomY) {
        return false;
    }
// pe x, linia merge mereu de la stanga la dreapta
    const double startX = leftTopX;
    const double endX = rightBottomX;

// pe y, diagonala decide daca linia coboara sau urca
    double startY = leftTopY;
    double endY = rightBottomY;
    if (lineDirection == Diagonal::BottomLeftToTopRight) {
        startY = rightBottomY;
        endY = leftTopY;
    
    }

    double base = std::sqrt((endX - startX) * (endX - startX) + (endY - startY) * (endY - startY));
    double numerator = std::abs((endX - startX) * (pointY - startY) - (endY - startY) * (pointX - startX));
    double distance = numerator / base;
    if(distance - Line::getStyle().getStrokeWidth() / 2 <= tolerance) {
        return true;
    }
    return false;
    
}
nlohmann::json Line::toJson() const  {
        nlohmann::json json;
        json = Shape::toJson();
        json["direction"] = diagonalToString(lineDirection);
        return json;
    }
void Line::setFillColor([[maybe_unused]] const Color& color) {
    throw InvalidOperationException("Cannot set fill color for a line. Use stroke color instead.");
}
void Line::setStyle([[maybe_unused]] const Color& fillColor, const Color& strokeColor, double strokeWidth) {
    Shape::setStyle(getStyle().getFillColor(), strokeColor, strokeWidth);
}
void Line::flip() {
    if (lineDirection == Diagonal::TopLeftToBottomRight) {
        lineDirection = Diagonal::BottomLeftToTopRight;
    } else {
        lineDirection = Diagonal::TopLeftToBottomRight;
    }
}
void Line::setFillOpacity([[maybe_unused]] double newOpacity) {
    throw InvalidOperationException("Cannot set fill opacity for a line. Use stroke opacity instead.");
}
void Line::describeExtra(std::ostream& os) const {
    os << ", direction: " << diagonalToString(lineDirection);
}

void Line::writeSvgAttributes(std::ostream& os) const {
    double x1, y1, x2, y2;
    if(lineDirection == Diagonal::TopLeftToBottomRight) {
        x1 = getPosition().getX();
        y1 = getPosition().getY();
        x2 = getPosition().getX() + getWidth();
        y2 = getPosition().getY() + getHeight();
    } else {
        x1 = getPosition().getX();
        y1 = getPosition().getY() + getHeight();
        x2 = getPosition().getX() + getWidth();
        y2 = getPosition().getY();
    }
    os << "line x1=\"" << x1 << "\" y1=\"" << y1 << "\" x2=\"" << x2 << "\" y2=\"" << y2 << "\"";
}