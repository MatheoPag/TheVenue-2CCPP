#pragma once

#include <string>

class Booking
{
private:
    std::string m_FirstName;
    std::string m_LastName;
public:
    Booking(const std::string &firstname, const std::string &lastname);
    const std::string GetName() const;
    void Describe() const;
    std::string GetRawInfos(const std::string& EventName) const;
};
