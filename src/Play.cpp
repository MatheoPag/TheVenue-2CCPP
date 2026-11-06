#include "Play.hpp"

Play::Play(int Id, const std::string& Name, const Date& EventDate, int Duration,
           double Price, const Time& StartTime, int RoomId, int NbSeats,
           int IntervalAfterAct, int IntervalDuration, int ActCount)
    : Event{Id, Name, EventDate, Duration, Price, StartTime, RoomId, NbSeats},
      m_IntervalAfterAct{IntervalAfterAct}, m_IntervalDuration{IntervalDuration}, m_ActCount{ActCount} {}

// TODO: placeholder bodies, the real logic comes later
bool Play::validate() const { return false; }

std::unique_ptr<Event> Play::clone() const { return nullptr; }

std::vector<std::string> Play::getParameters() const { return {}; }

bool Play::setParameter(const std::string&, const std::string&) { return false; }

void Play::display() const {}
