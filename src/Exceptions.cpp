//
// Created by vlad on 11/29/26.
//
#include "Exceptions.h"


LineException::LineException(const std::string& message)
    : std::runtime_error(message) {}

InvalidValueException::InvalidValueException(const std::string& message)
    : LineException(message) {}

NotFoundException::NotFoundException(const std::string& message)
    : LineException(message) {}

InvalidOperationException::InvalidOperationException(const std::string& message)
    : LineException(message) {}

FileException::FileException(const std::string& message)
    : LineException(message) {}