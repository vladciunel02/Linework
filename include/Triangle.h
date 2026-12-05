//
// Created by vlad on 12/06/26.
//
#ifndef PROIECTPOO_TRIANGLE_H
#define PROIECTPOO_TRIANGLE_H

#include "Shape.h"
#include <json/json.hpp>
class Triangle : public Shape {
private:
    void writeSvgAttributes(std::ostream& os) const override;
public:
    Triangle(const Style &style, const Point &position, double width, double height);
    bool containsPoint(const Point &point, double tolerance) const override;
    std::unique_ptr<Shape> clone() const override;
    double perimeter() const override;
    double area() const override;
    static std::unique_ptr<Triangle> fromJson(const nlohmann::json &json);
protected:
    std::string getShapeType() const override { return "Triangle"; }
    
};

#endif //PROIECTPOO_TRIANGLE_H