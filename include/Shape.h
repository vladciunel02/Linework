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
    virtual void describeExtra(std::ostream& os) const;
    virtual void writeSvgAttributes(std::ostream& os) const = 0;
public:
    enum class alignment {
        Left,
        Center,
        Right,
        Top,
        Middle,
        Bottom
    };
    void moveTo(const Point &newPosition);
    void moveBy(double xOffset, double yOffset);
    void resize(double newWidth, double newHeight);
    void setStrokeColor(const Color& color);
    void setStrokeWidth(double newWidth);
    void setStrokeOpacity(double newOpacity);
    virtual void setFillOpacity(double newOpacity);
    void setStrokePattern(Style::StrokePattern newPattern);
    void scale(double factor);
    void describe(std::ostream& os) const;
    void writeSvg(std::ostream& os) const;
    virtual void setFillColor(const Color& color);
    virtual void setStyle(const Color& fillColor, const Color& strokeColor, double strokeWidth);
    virtual bool containsPoint(const Point &point, double tolerance) const = 0;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual double perimeter() const = 0;
    virtual double area() const = 0;
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape);
    double getWidth() const { return width; }
    double getHeight() const { return height; }
    const Style& getStyle() const { return style; }
    Shape(const Style &style, const Point &position, double width, double height);
    virtual std::string getShapeType() const = 0;
    Point getPosition() const { return position; }
    virtual void validateSize(double newWidth, double newHeight) const;
    virtual nlohmann::json toJson() const;
    virtual ~Shape() = default;
    

};
#endif //PROIECTPOO_SHAPE_H
