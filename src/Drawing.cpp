//
// Created by vlad on 10/27/26.
//
#include "Drawing.h"
#include "internal/NameHelper.h"
#include <stdexcept>
#include <json/json.hpp>
#include <fstream>
#include <ranges>
#include <iomanip>
#include <sstream>
#include "Shape.h"
#include "Ellipse.h"
#include "Rectangle.h"
#include "Exceptions.h"
#include "internal/JsonHelper.h"
#include "ShapeFactory.h"
#include "internal/ColorHelper.h"
namespace{    
    std::unique_ptr<Shape> makeShape(const std::string& type, const Style& style, const Point& position,
                                      double width, double height) {
        if(type == "ellipse" || type == "Ellipse") {
            return std::make_unique<Ellipse>(style, position, width, height);
        } else if(type == "rectangle" || type == "Rectangle") {
            return std::make_unique<Rectangle>(style, position, width, height);
        } 
        else {
            throw InvalidValueException("Unknown shape type: " + type);
        }
    }
   
}
Drawing::Drawing(const std::string& name, const Canvas& canvas) : name(name), canvas(canvas) {
    if(!isValidName(name)) {
        throw InvalidValueException("Invalid drawing name");
    }
}
int Drawing::getLayerIndex(const std::string& layerName) const {
    for(size_t i = 0; i < layers.size(); ++i) {
        if(layers[i].getName() == layerName) {
            return static_cast<int>(i);
        }
    }
    return -1; // Layer not found
}
void Drawing::addLayer(const Layer& layer) {
    for(const auto& existingLayer : layers) {
        if(existingLayer.getName() == layer.getName()) {
            throw InvalidValueException("Layer with the same name already exists");
        }
    }
    layers.push_back(layer);
}
void Drawing::removeLayer(const std::string& layerName) {
    for(auto it = layers.begin(); it != layers.end(); ++it) {
        if(it->getName() == layerName) {
            layers.erase(it);
            return;
        }
    }
    throw NotFoundException("Layer not found");
}
Layer& Drawing::getLayer(const std::string& layerName) {
    for(auto& layer : layers){
        if(layer.getName() == layerName) {
            return layer;
        }
    }
    throw NotFoundException("Layer not found");
}
Shape* Drawing::getShapeUnderCursor(const Point& cursorPosition, double tolerance) {
    Layer* layer = getLayerUnderCursor(cursorPosition, tolerance);
    if(layer != nullptr) {
        return layer->getShapeUnderCursor(cursorPosition, tolerance);
    }
    return nullptr;
}
Layer* Drawing::getLayerUnderCursor(const Point& cursorPosition, double tolerance){
    for(auto &layer : layers | std::views::reverse) { // e ca cel cu iterator doar ca mai usor de citit
        if(!layer.isVisible()) {
            continue; 
        }
        const Shape* shape = layer.getShapeUnderCursor(cursorPosition, tolerance);
        if(shape != nullptr) {
            return &layer;
        }
    }
    return nullptr;
}
void Drawing::renameLayer(const std::string& oldName, const std::string& newName) {
    if(newName == oldName) {
        throw InvalidValueException("New name is the same as the old name");
    }
    Layer& layer = getLayer(oldName);
    for(const auto& existingLayer : layers) {
        if(existingLayer.getName() == newName) {
            throw InvalidValueException("Layer with the same name already exists");
        }
    }
    layer.rename(newName);
}
Drawing Drawing::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if(!file.is_open()){
        throw FileException("Could not open file " + filename);
    }
    nlohmann::json json = nlohmann::json::parse(file);
    std::string drawingName = json.at("name").get<std::string>(); // convert to std::string
    int canvasWidth = json.at("canvas").at("width").get<int>();
    int canvasHeight = json.at("canvas").at("height").get<int>();
    Canvas canvas(canvasWidth, canvasHeight);
    Drawing drawing(drawingName, canvas);
    for(const auto& layerJson : json.at("layers")) {
        std::string layerName = layerJson.at("name").get<std::string>();
        Layer layer(layerName);
        layer.setVisible(layerJson.value("visible", true)); 
        for(const auto& shapeJson : layerJson.at("shapes")) {
            std::unique_ptr<Shape> shape = ShapeFactory::createShape(shapeJson);
            layer.addShape(std::move(shape));
        }
        drawing.addLayer(layer);    
     }
     return drawing;
    }
nlohmann::json Drawing::saveToJson(const Drawing& drawing) {
    nlohmann::json json;
    json["name"] = drawing.name;
    json["canvas"]["width"] = drawing.canvas.getWidth();
    json["canvas"]["height"] = drawing.canvas.getHeight();
    for(const auto& layer : drawing.layers) {
        nlohmann::json layerJson;
        layerJson["name"] = layer.getName();
        layerJson["visible"] = layer.isVisible();
        layerJson["shapes"] = nlohmann::json::array();
        
        for(const auto& shape : layer.getShapes()) {
            nlohmann::json shapeJson;
            shapeJson = shape->toJson();
            layerJson["shapes"].push_back(shapeJson);
        }
        json["layers"].push_back(layerJson);
    }
    return json;
}
void Drawing::saveToFile(const std::string& filename) const {
    nlohmann::json json = saveToJson(*this);
    std::ofstream file(filename);
    if(!file.is_open()){
        throw FileException("Could not open file " + filename);
    }
    file << std::setw(4) << json << std::endl;
}
Shape* Drawing::createShape(const std::string& layerName, 
    const std::string& type, const Style& style, const Point& position, double width, double height) {
    Layer& layer = getLayer(layerName);
    std::unique_ptr<Shape> shape = makeShape(type, style, position, width, height);
    Shape* shapePtr = shape.get();
    layer.addShape(std::move(shape));
    return shapePtr;
}
void Drawing::resizeCanvas(int newWidth, int newHeight) {
    if(newWidth <= 0 || newHeight <= 0) {
        throw InvalidValueException("Canvas dimensions must be positive");
    }
    canvas.resize(newWidth, newHeight);
}
void Drawing::setName(const std::string& newName) {
    if(!isValidName(newName)) {
        throw InvalidValueException("Invalid drawing name");
    }
    name = newName;
}
std::ostream& operator<<(std::ostream& os, const Drawing& drawing) {
    os << "Drawing: " << drawing.name << "\n";
    os << drawing.canvas << "\n";
    for(const auto& layer : drawing.layers) {
        os << layer << "\n";
    }
    return os;
}

void Drawing::exportToSvg(const std::string& filename) const {
    std::ofstream file(filename);
    if(!file.is_open()){
        throw FileException("Could not open file " + filename);
    }
    file << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << canvas.getWidth() 
         << "\" height=\"" << canvas.getHeight() << "\">\n";
    for(const auto& layer : layers) {
            layer.writeSvg(file);
        
    }
    file << "</svg>\n";
}

void Drawing::moveLayer(const std::string& layerName, int index) {
    int layerCount = static_cast<int>(layers.size());
    for(int i = 0; i < layerCount; i++){
        if(layers[i].getName() == layerName){
            if(index < 0 || index >= layerCount) {
                throw InvalidValueException("Index out of bounds");
            }
            if(i == index){
                return;
            }
            if(i < index) {
                for(int j = i; j < index; j++){
                    swap(layers[j], layers[j + 1]);
                }
            }
            else{
                for(int j = i; j > index; j--){
                    swap(layers[j], layers[j - 1]);
                }
            }
            return;
        }
    }
    throw NotFoundException("Layer not found");
}
void Drawing::moveLayerUp(const std::string& layerName){
    moveLayer(layerName, getLayerIndex(layerName) + 1);
}

void Drawing::moveLayerDown(const std::string& layerName){
    moveLayer(layerName, getLayerIndex(layerName) - 1);
}