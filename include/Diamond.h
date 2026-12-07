//
// Created by vlad on 12/08/26.
//
#ifndef PROIECTPOO_DIAMOND_H
#define PROIECTPOO_DIAMOND_H
#include "Shape.h"
#include <json/json.hpp>
class Diamond : public Shape {
private:
    void writeSvgAttributes(std::ostream& os) const override;
public:
    Diamond(const Style &style, const Point &position, double width, double height);
    bool containsPoint(const Point &point, double tolerance) const override;
    std::unique_ptr<Shape> clone() const override;
    double perimeter() const override;
    double area() const override;
    static std::unique_ptr<Diamond> fromJson(const nlohmann::json &json);
protected:
    std::string getShapeType() const override { return "Diamond"; }
    
};

#endif //PROIECTPOO_DIAMOND_H