#include "Play.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include <iostream>

Play::Play(const std::string& Name, const std::string& EventDate, std::size_t Duration,
           double Price, std::size_t StartTime, std::size_t NbSeats,
           std::size_t IntervalAfterAct, std::size_t IntervalDuration, std::size_t ActCount)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
      m_IntervalAfterAct{IntervalAfterAct}, m_IntervalDuration{IntervalDuration}, m_ActCount{ActCount} {
    if (ActCount == 0) {
        throw InvalideArg{"ActCount must be greater than 0"};
    }
    // IntervalAfterAct = 0 means no interval, and there is never an interval after the last act
    if (IntervalAfterAct >= ActCount) {
        throw InvalideArg{"IntervalAfterAct must be lower than ActCount [IntervalAfterAct "
                          + std::to_string(IntervalAfterAct) + ", ActCount " + std::to_string(ActCount) + "]"};
    }
    if (IntervalAfterAct == 0 && IntervalDuration != 0) {
        throw InvalideArg{"IntervalDuration must be 0 when there is no interval"};
    }
    // The interval is part of the duration of the play
    if (IntervalDuration >= Duration) {
        throw InvalideArg{"IntervalDuration must be lower than Duration"};
    }
}

// TODO: placeholder bodies, the real logic comes later
bool Play::validate() const { return false; }

std::unique_ptr<Event> Play::clone() const { return nullptr; }

std::vector<std::string> Play::getParameters() const { return {}; }

bool Play::setParameter(const std::string&, const std::string&) { return false; }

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
