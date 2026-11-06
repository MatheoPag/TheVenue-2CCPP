#include "Play.hpp"

Play::Play(const std::string& Name, const std::string& EventDate, std::size_t Duration,
           double Price, std::size_t StartTime, std::size_t NbSeats,
           std::size_t IntervalAfterAct, std::size_t IntervalDuration, std::size_t ActCount)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
      m_IntervalAfterAct{IntervalAfterAct}, m_IntervalDuration{IntervalDuration}, m_ActCount{ActCount} {}

// TODO: placeholder bodies, the real logic comes later
bool Play::validate() const { return false; }

std::unique_ptr<Event> Play::clone() const { return nullptr; }

std::vector<std::string> Play::getParameters() const { return {}; }

bool Play::setParameter(const std::string&, const std::string&) { return false; }

void Play::display() const {}
