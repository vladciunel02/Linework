//
// Created by vlad on 11/29/26.
//
#include "Exceptions.h"



LineworkException::LineworkException(const std::string& message)
    : std::runtime_error(message) {}

InvalidValueException::InvalidValueException(const std::string& message)
    : LineworkException(message) {}

NotFoundException::NotFoundException(const std::string& message)
    : LineworkException(message) {}

InvalidOperationException::InvalidOperationException(const std::string& message)
    : LineworkException(message) {}

FileException::FileException(const std::string& message)
    : LineworkException(message) {}