//
// Created by vlad on 10/26/26.
//
#include "Style.h"

#include <iostream>
#include <stdexcept>
#include <cmath>
#include "Exceptions.h"
Style::Style(const Color &fillColor, const Color &strokeColor, double strokeWidth, double fillOpacity,
                double strokeOpacity, Style::StrokePattern strokePattern)
    : fillColor(fillColor), strokeColor(strokeColor), strokeWidth(strokeWidth), fillOpacity(fillOpacity), 
        strokeOpacity(strokeOpacity), strokePattern(strokePattern) {
        if(strokeWidth < 0 || std::isnan(strokeWidth)) {
            throw InvalidValueException("Stroke width must be a non-negative number.");
        }
        if(fillOpacity < 0.0 || fillOpacity > 1.0 || std::isnan(fillOpacity)) {
            throw InvalidValueException("Fill opacity must be between 0.0 and 1.0.");
        }
        if(strokeOpacity < 0.0 || strokeOpacity > 1.0 || std::isnan(strokeOpacity)) {
            throw InvalidValueException("Stroke opacity must be between 0.0 and 1.0.");
        }
    }

std::ostream& operator<<(std::ostream& os, const Style& style) {
    os << "Fill: " << style.fillColor << ", Stroke: " << style.strokeColor << ", Width: " << style.strokeWidth
        << ", Fill Opacity: " << style.fillOpacity << ", Stroke Opacity: " << style.strokeOpacity
        << ", Stroke Pattern: " << Style::getStrokePatternAsString(style.strokePattern);
    return os;
}

std::string Style::getStrokePatternAsString(Style::StrokePattern strokePattern) {
    switch(strokePattern) {
        case StrokePattern::Solid:
            return "solid";
        case StrokePattern::Dashed:
            return "dashed";
        case StrokePattern::Dotted:
            return "dotted";
        default:
            throw InvalidValueException("Unknown stroke pattern");
    }
}

Style::StrokePattern Style::getStrokePatternFromString(const std::string& pattern) {
    if(pattern == "solid") {
        return StrokePattern::Solid;
    } else if(pattern == "dashed") {
        return StrokePattern::Dashed;
    } else if(pattern == "dotted") {
        return StrokePattern::Dotted;
    } else {
        throw InvalidValueException("Unknown stroke pattern string: " + pattern);
    }
}