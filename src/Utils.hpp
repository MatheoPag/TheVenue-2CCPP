#pragma once
#include <string>

// MaxRange = 0 : no max check
int ConvertInputToInt(const std::string& Input, const int& MaxRange = 0);
std::string MinutesToHour(std::size_t Minutes);