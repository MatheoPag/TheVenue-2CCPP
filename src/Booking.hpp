#pragma once
#include <string>
#include <vector>
#include <tuple>
class Room;
class Event;
class Booking
{
private:
    std::string m_FirstName;
    std::string m_LastName;
public:
    Booking(const std::string &firstname, const std::string &lastname);
    Booking& operator=(const Booking& other);
    const std::string GetName() const;
    void Describe() const;
    std::string GetRawInfos(const std::string& EventName) const;
};

std::tuple<int, std::string, std::string> BookingForm(const std::vector<std::pair<Room*,Event*>>& programmeList);