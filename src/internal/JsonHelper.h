//
// Created by vlad on 11/24/26.
//

#ifndef PROIECTPOO_JSONHELPER_H
#define PROIECTPOO_JSONHELPER_H
#include "Point.h"
#include "Style.h"
#include "Shape.h"
#include <json/json.hpp>
#include <memory>
    Point readPoint(const nlohmann::json& json);
    Color readColor(const nlohmann::json& json);
    Style readStyle(const nlohmann::json& json);
     template<typename T>
    std::unique_ptr<T> readBoxShape(const nlohmann::json& json){
        return std::make_unique<T>(readStyle(json.at("style")), readPoint(json.at("position")),
                           json.at("width").get<double>(), json.at("height").get<double>());
    }
    
#endif //PROIECTPOO_JSONHELPER_H
