//
// Created by vlad on 11/29/26.
//
#ifndef PROIECTPOO_EXCEPTIONS_H
#define PROIECTPOO_EXCEPTIONS_H
#include <stdexcept>
#include <string>

class LineException : public std::runtime_error {
public:
    explicit LineException(const std::string& message);
};
class InvalidValueException : public LineException {
public:
    explicit InvalidValueException(const std::string& message);
};

class NotFoundException : public LineException {
public:
    explicit NotFoundException(const std::string& message);
};

class InvalidOperationException : public LineException {
public:
    explicit InvalidOperationException(const std::string& message);
};

class FileException : public LineException {
public:
    explicit FileException(const std::string& message);
};
#endif //PROIECTPOO_EXCEPTIONS_H