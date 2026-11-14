#pragma once
#include <cstddef>
#include <string>
#include "CustomError.hpp"
#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/ioctl.h>
    #include <unistd.h>
#endif

// MaxRange = 0 : no max check
int ConvertInputToInt(const std::string& Input, const int& MaxRange = 0);

// Whole non-negative integer of at most 9 digits, throws InvalideArg otherwise
std::size_t ConvertToSizeT(const std::string& Value, const std::string& FieldName);

// Price written "15", "15.5" or "15.50", throws InvalideArg otherwise
double ConvertToPrice(const std::string& Value, const std::string& FieldName);

// Throws InvalideArg if the field is blank or contains ';'
void CheckTextField(const std::string& Value, const std::string& FieldName);

// Throws InvalideArg if the date is not a real date written YYYY-MM-DD
void CheckDate(const std::string& Value, const std::string& FieldName);
std::string MinutesToHour(std::size_t Minutes);

// Hour written "20h30" or "20h", throws InvalideArg otherwise
std::size_t HourToMinutes(const std::string& Value, const std::string& FieldName);

int GetTerminalHeight();
void ClearScreen();