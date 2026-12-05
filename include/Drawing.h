//
// Created by vlad on 10/27/26.
//

#ifndef PROIECTPOO_DRAWING_H
#define PROIECTPOO_DRAWING_H
#include "Layer.h"
#include <vector>
#include <string>
#include <ostream>
#include <json/json.hpp>
#include "Canvas.h"
class Drawing{
private:
    std::string name;
    Canvas canvas;
    std::vector<Layer> layers;
    int getLayerIndex(const std::string& layerName) const;
public:
    Drawing(const std::string& name, const Canvas& canvas);
    void addLayer(const Layer& layer);
    void removeLayer(const std::string& layerName);
    Layer& getLayer(const std::string& layerName);
    Shape* getShapeUnderCursor(const Point& cursorPosition, double tolerance);
    Layer* getLayerUnderCursor(const Point& cursorPosition, double tolerance);
    const std::string& getName() const { return name; }
    const Canvas& getCanvas() const { return canvas; }
    void renameLayer(const std::string& oldName, const std::string& newName);
    static Drawing loadFromFile(const std::string& filename);
    static nlohmann::json saveToJson(const Drawing& drawing);
    void saveToFile(const std::string& filename) const;
    void saveFile(const std::string& filename, std::ostream& os) const;
    const std::vector<Layer>& getLayers() const { return layers; }
    Shape* createShape(const std::string& layerName, 
        const std::string& type, const Style& style, const Point& position, double width, double height);
    friend std::ostream& operator<<(std::ostream& os, const Drawing& drawing);
    void resizeCanvas(int newWidth, int newHeight);
    void setName(const std::string& newName);
    void exportToSvg(const std::string& filename) const;
    void moveLayerUp(const std::string& layerName);
    void moveLayerDown(const std::string& layerName);
    void moveLayer(const std::string& name, int index);
};
#endif //PROIECTPOO_DRAWING_H
