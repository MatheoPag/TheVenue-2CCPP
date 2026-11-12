#pragma once

#include <stdexcept>
#include <string>

class UnknownTypeError : public std::runtime_error {
public:
    explicit UnknownTypeError(const std::string& msg)
        : std::runtime_error{msg} {}
};

class InvalideArg : public std::runtime_error {
public:
    explicit InvalideArg(const std::string& msg)
        : std::runtime_error{msg} {}
};
class FileCreationTypeError : public std::runtime_error {
public:
    explicit FileCreationTypeError(const std::string& msg)
        : std::runtime_error{msg} {}
};

class FileWriteError : public std::runtime_error {
public:
    explicit FileWriteError(const std::string& msg)
        : std::runtime_error{msg} {}
};

class BookingError : public std::runtime_error {
public:
    explicit BookingError(const std::string& msg)
        : std::runtime_error{msg} {}
};
