#include "Play.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include <iostream>

Play::Play(const std::string& Name, const std::string& EventDate, std::size_t Duration,
        double Price, std::size_t StartTime, std::size_t NbSeats,
        std::size_t IntervalAfterAct, std::size_t IntervalDuration, std::size_t ActCount)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
    m_IntervalAfterAct{IntervalAfterAct}, m_IntervalDuration{IntervalDuration}, m_ActCount{ActCount} {
    CheckPlayRules();
}

void Play::CheckPlayRules() const {
    if (m_ActCount == 0) {
        throw InvalideArg{"ActCount must be greater than 0"};
    }
    // IntervalAfterAct = 0 means no interval, and there is never an interval after the last act
    if (m_IntervalAfterAct >= m_ActCount) {
        throw InvalideArg{"IntervalAfterAct must be lower than ActCount [IntervalAfterAct "
                        + std::to_string(m_IntervalAfterAct) + ", ActCount " + std::to_string(m_ActCount) + "]"};
    }
    if (m_IntervalAfterAct == 0 && m_IntervalDuration != 0) {
        throw InvalideArg{"IntervalDuration must be 0 when there is no interval"};
    }
    // The interval is part of the duration of the play
    if (m_IntervalDuration >= GetDuration()) {
        throw InvalideArg{"IntervalDuration must be lower than Duration"};
    }
}

void Play::validate() const {
    Event::validate();
    CheckPlayRules();
}

std::unique_ptr<Event> Play::clone() const { return std::make_unique<Play>(*this); }

std::vector<std::string> Play::getParameters() const {
    std::vector<std::string> Parameters = Event::getParameters();
    Parameters.insert(Parameters.end(), {"ActCount", "IntervalAfterAct", "IntervalDuration"});
    return Parameters;
}

std::string Play::getParameter(const std::string& name) const {
    if (name == "ActCount") { return std::to_string(m_ActCount); }
    if (name == "IntervalAfterAct") { return std::to_string(m_IntervalAfterAct); }
    if (name == "IntervalDuration") { return MinutesToHour(m_IntervalDuration); }
    return Event::getParameter(name);
}

bool Play::setParameter(const std::string& name, const std::string& value) {
    if (name == "ActCount") {
        m_ActCount = ConvertToSizeT(value, name);
    } else if (name == "IntervalAfterAct") {
        m_IntervalAfterAct = ConvertToSizeT(value, name);
    } else if (name == "IntervalDuration") {
        m_IntervalDuration = HourToMinutes(value, name);
    } else {
        return Event::setParameter(name, value);
    }
    return true;
}

void Play::display() const {
    std::cout << "[Play]\n";
    eventDisplay();
    playDisplay();
    std::cout << "\n";
}

std::string Play::GetType() const { return "PLAY"; }
std::string Play::GetExtraRawInfos() const {
    return ";" + std::to_string(m_ActCount) + ";" + std::to_string(m_IntervalAfterAct) + ";" + std::to_string(m_IntervalDuration);
}

void Play::playDisplay() const {
    std::cout << "  " << GetDuration() << " min, interval after act "
              << m_IntervalAfterAct << "\n";
}

std::string Play::GetDetail() const{
    return std::to_string(m_ActCount) + " Acte " + ", Entracte après l'acte " + std::to_string(m_IntervalAfterAct)  + " pendant " + std::to_string(m_IntervalDuration)+ "min" ;
};
