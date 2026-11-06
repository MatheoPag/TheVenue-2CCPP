#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Screening : public Event
{
private:
    int m_AgeRating;

public:
    Screening(int Id, const std::string& Name, const Date& EventDate, int Duration,
              double Price, const Time& StartTime, int RoomId, int NbSeats,
              int AgeRating);

    bool validate() const override;
    std::unique_ptr<Event> clone() const override;
    std::vector<std::string> getParameters() const override;
    bool setParameter(const std::string& name, const std::string& value) override;
    void display() const override;
};
