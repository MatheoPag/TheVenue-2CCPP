#pragma once

#include <stdexcept>
#include <string>

class UnknownTypeError : public std::runtime_error {
public:
    explicit UnknownTypeError(const std::string& Msg)
        : std::runtime_error{Msg} {}
};

class InvalideArg : public std::runtime_error {
public:
    explicit InvalideArg(const std::string& Msg)
        : std::runtime_error{Msg} {}
};
class FileCreationTypeError : public std::runtime_error {
public:
    explicit FileCreationTypeError(const std::string& Msg)
        : std::runtime_error{Msg} {}
};

class FileWriteError : public std::runtime_error {
public:
    explicit FileWriteError(const std::string& Msg)
        : std::runtime_error{Msg} {}
};

class BookingError : public std::runtime_error {
public:
    explicit BookingError(const std::string& Msg)
        : std::runtime_error{Msg} {}
};
