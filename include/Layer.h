//
// Created by vlad on 10/27/26.
//

#ifndef PROIECTPOO_LAYER_H
#define PROIECTPOO_LAYER_H
#include <string>
#include "Shape.h"
#include <vector>
#include <memory>
class Layer{
    private:
    std::string name;
    std::vector<std::unique_ptr<Shape>> shapes;
    bool visible = true;
    
    public:
    explicit Layer(const std::string& name);
    //copy contructor pentru duplicate layer
    Layer(const Layer& other);
    const std::string& getName() const{return name;}
    void rename(const std::string &name); 
    void addShape(std::unique_ptr<Shape> shape);
    void bringToFront(const Shape* shape);
    void sendToBack(const Shape* shape);
    void deleteShape(const Shape* shape);
    bool isVisible() const { return visible; }
    void setVisible(bool newVisible);
    void writeSvg(std::ostream& os) const;
    void clear();
    const std::vector<std::unique_ptr<Shape>>& getShapes() const { return shapes; }
    Shape* getShapeUnderCursor(const Point &cursorPosition, double tolerance);
    friend std::ostream& operator<<(std::ostream& os, const Layer& layer);
    friend void swap(Layer& first, Layer& second) noexcept;
    Layer& operator=( Layer other);
    ~Layer() = default;
    
};
#endif //PROIECTPOO_LAYER_H
