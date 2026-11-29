//
// Created by vlad on 10/26/26.
//

#ifndef PROIECTPOO_SHAPE_H
#define PROIECTPOO_SHAPE_H
#include "Style.h"
#include "Point.h"
#include <json/json.hpp>
#include <string>
#include <memory>
class Shape{
private:
    Style style;
    Point position;
    double width;
    double height;
    static void checkFiniteSize(double newWidth, double newHeight);
public:
    void moveTo(const Point &newPosition);
    void moveBy(double xOffset, double yOffset);
    void resize(double newWidth, double newHeight);
    void setFillColor(const Color& color);
    void setStrokeColor(const Color& color);
    void setStrokeWidth(double newWidth);
    void setStyle(const Color& fillColor, const Color& strokeColor, double strokeWidth);
    void scale(double factor);
    virtual bool containsPoint(const Point &point, double tolerance) const = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual double perimeter() const = 0;
    virtual double area() const = 0;
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape);
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    Style getStyle() const { return style; }
    Shape(const Style &style, const Point &position, double width, double height);
    virtual std::string getShapeType() const = 0;
    Point getPosition() const { return position; }
    virtual void validateSize(double newWidth, double newHeight) const;
    virtual nlohmann::json toJson() const;
    virtual void changeFillColor(const Color& color) { style.setFillColor(color); }
    virtual ~Shape() = default;
    

};
#endif //PROIECTPOO_SHAPE_H
