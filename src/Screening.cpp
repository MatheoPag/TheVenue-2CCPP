#include "Screening.hpp"

Screening::Screening(int Id, const std::string& Name, const Date& EventDate, int Duration,
                     double Price, const Time& StartTime, int RoomId, int NbSeats,
                     int AgeRating)
    : Event{Id, Name, EventDate, Duration, Price, StartTime, RoomId, NbSeats},
      m_AgeRating{AgeRating} {}

bool Screening::validate() const { return true; }

std::unique_ptr<Event> Screening::clone() const { return nullptr; }

std::vector<std::string> Screening::getParameters() const { return {}; }

bool Screening::setParameter(const std::string&, const std::string&) { return false; }

void Screening::display() const {}
