#include "Play.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include <iostream>

Play::Play() : Event{}, m_IntervalAfterAct{0}, m_IntervalDuration{0}, m_ActCount{0} {}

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

void Play::Validate() const {
    Event::Validate();
    CheckPlayRules();
}

std::unique_ptr<Event> Play::Clone() const { return std::make_unique<Play>(*this); }

std::vector<std::string> Play::GetParameters() const {
    std::vector<std::string> Parameters = Event::GetParameters();
    Parameters.insert(Parameters.end(), {"ActCount", "IntervalAfterAct", "IntervalDuration"});
    return Parameters;
}

std::string Play::GetParameter(const std::string& Name) const {
    if (Name == "ActCount") { return std::to_string(m_ActCount); }
    if (Name == "IntervalAfterAct") { return std::to_string(m_IntervalAfterAct); }
    if (Name == "IntervalDuration") { return MinutesToHour(m_IntervalDuration); }
    return Event::GetParameter(Name);
}

bool Play::SetParameter(const std::string& Name, const std::string& Value) {
    if (Name == "ActCount") {
        m_ActCount = ConvertToSizeT(Value, Name);
    } else if (Name == "IntervalAfterAct") {
        m_IntervalAfterAct = ConvertToSizeT(Value, Name);
    } else if (Name == "IntervalDuration") {
        m_IntervalDuration = HourToMinutes(Value, Name);
    } else {
        return Event::SetParameter(Name, Value);
    }
    return true;
}

bool Play::IsSavedAsMinutes(const std::string& Name) const {
    return Name == "IntervalDuration" || Event::IsSavedAsMinutes(Name);
}

void Play::Display() const {
    std::cout << "[Play]\n";
    EventDisplay();
    PlayDisplay();
    std::cout << "\n";
}

std::string Play::GetType() const { return "PLAY"; }
std::string Play::GetExtraRawInfos() const {
    return ";" + std::to_string(m_ActCount) + ";" + std::to_string(m_IntervalAfterAct) + ";" + std::to_string(m_IntervalDuration);
}

void Play::PlayDisplay() const {
    std::cout << "  " << GetDuration() << " min, interval after act "
              << m_IntervalAfterAct << "\n";
}

std::string Play::GetDetail() const{
    return std::to_string(m_ActCount) + " Acte " + ", Entracte après l'acte " + std::to_string(m_IntervalAfterAct)  + " pendant " + std::to_string(m_IntervalDuration)+ "min" ;
};
