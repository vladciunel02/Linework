//
// Created by vlad on 10/25/26.
//

#ifndef PROIECTPOO_STYLE_H
#define PROIECTPOO_STYLE_H
#include "Color.h"
class Style {
public:
    enum class StrokePattern {
        Solid,
        Dashed,
        Dotted
    };
private:
    Color fillColor;
    Color strokeColor;
    double strokeWidth;
    double fillOpacity;
    double strokeOpacity;
    StrokePattern strokePattern;
public:
    Style(const Color &fillColor, const Color &strokeColor, double strokeWidth, double fillOpacity = 1.0,
                double strokeOpacity = 1.0, StrokePattern strokePattern = StrokePattern::Solid);
    
    Color getFillColor() const { return fillColor; }
    Color getStrokeColor() const { return strokeColor; }
    double getStrokeWidth() const { return strokeWidth; }
    double getFillOpacity() const { return fillOpacity; }
    double getStrokeOpacity() const { return strokeOpacity; }
    StrokePattern getStrokePattern() const { return strokePattern; }
    static std::string getStrokePatternAsString(StrokePattern strokePattern);
    static StrokePattern getStrokePatternFromString(const std::string& pattern);
    friend std::ostream& operator<<(std::ostream& os, const Style& style);
};

#endif //PROIECTPOO_STYLE_H
