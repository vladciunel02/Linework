//
// Created by vlad on 10/26/26.
//
#include "Shape.h"
#include "Exceptions.h"
#include <stdexcept>
#include <cmath>
#include "internal/ColorHelper.h"

Shape::Shape(const Style &style, const Point &position, double width, double height)
    : style{style}, position{position}, width{width}, height{height} {
        checkFiniteSize(width, height);

    }
void Shape::describeExtra(std::ostream& /*os*/) const {
    // it does nothing in base class
}
void Shape::describe(std::ostream& os) const {
    os << getShapeType() << " at " << position << " with width " << width
       << ", height " << height << ", style: " << style;
    describeExtra(os);
}
std::ostream& operator<<(std::ostream& os, const Shape& shape) {
    shape.describe(os);
    return os;
}
void Shape::validateSize (double newWidth, double newHeight) const {
    if (newWidth <= 0 || newHeight <= 0) {
        throw InvalidValueException("Width and height must be positive.");
    }
}
void Shape::checkFiniteSize(double newWidth, double newHeight) {
    if (!std::isfinite(newWidth) || !std::isfinite(newHeight)) {
        throw InvalidValueException("Width and height must be finite numbers.");
    }
    if(newWidth < 0 || newHeight < 0) {
        throw InvalidValueException("Width and height must be positive.");
    }
}
void Shape::moveTo(const Point &newPosition) {
    position = newPosition;
}
void Shape::moveBy(double xOffset, double yOffset) {
    position = position.moveBy(xOffset, yOffset);
}
void Shape::resize(double newWidth, double newHeight) {
    checkFiniteSize(newWidth, newHeight);
    validateSize(newWidth, newHeight);
    width = newWidth;
    height = newHeight;
}
void Shape::setStrokeColor(const Color& color){
    Style newStyle(style.getFillColor(), color, style.getStrokeWidth());
    style = newStyle;
}
void Shape::setStrokeWidth(double newWidth){
    Style newStyle(style.getFillColor(), style.getStrokeColor(), newWidth);
    style = newStyle;
}
void Shape::setStyle(const Color& fillColor, const Color& strokeColor, double strokeWidth){
    Style newStyle(fillColor, strokeColor, strokeWidth);
    style = newStyle;
}
void Shape::scale(double factor) {
    if (factor <= 0) {
        throw InvalidValueException("Scale factor must be positive.");
    }
    resize(width * factor, height * factor);
}
void Shape::setFillColor(const Color& color) {
    Style newStyle(color, style.getStrokeColor(), style.getStrokeWidth());
    style = newStyle;
}

void Shape::writeSvg(std::ostream& os) const{
    os << "<";
    writeSvgAttributes(os);
    os << " fill=\"" << colorToHex(style.getFillColor()) << "\""
       << " stroke=\"" << colorToHex(style.getStrokeColor()) << "\""
       << " stroke-width=\"" << style.getStrokeWidth() << "\"/>";
}

nlohmann::json Shape::toJson() const {
    nlohmann::json shapeJson;
    shapeJson["type"] = getShapeType();
    shapeJson["position"]["x"] = getPosition().getX();
    shapeJson["position"]["y"] = getPosition().getY();
    shapeJson["style"]["fill"] = colorToHex(getStyle().getFillColor());
    shapeJson["style"]["stroke"] = colorToHex(getStyle().getStrokeColor());
    shapeJson["style"]["strokeWidth"] = getStyle().getStrokeWidth();
    shapeJson["width"] = getWidth();
    shapeJson["height"] = getHeight();
    return shapeJson;
}