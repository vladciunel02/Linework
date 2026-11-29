//
// Created by vlad on 11/29/26.
//
#ifndef PROIECTPOO_EXCEPTIONS_H
#define PROIECTPOO_EXCEPTIONS_H
#include <stdexcept>
#include <string>

class LineworkException : public std::runtime_error {
public:
    explicit LineworkException(const std::string& message);
};
class InvalidValueException : public LineworkException {
public:
    explicit InvalidValueException(const std::string& message);
};

class NotFoundException : public LineworkException {
public:
    explicit NotFoundException(const std::string& message);
};

class InvalidOperationException : public LineworkException {
public:
    explicit InvalidOperationException(const std::string& message);
};

class FileException : public LineworkException {
public:
    explicit FileException(const std::string& message);
};
#endif //PROIECTPOO_EXCEPTIONS_H