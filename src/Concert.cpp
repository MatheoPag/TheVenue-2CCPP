#include "Concert.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

Concert::Concert(const std::string& Name, const std::string& EventDate, std::size_t Duration,
                double Price, std::size_t StartTime, std::size_t NbSeats,
                const std::string& MusicType, std::size_t SoundCheckTime, std::size_t SoundCheckDuration)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
        m_MusicType{MusicType}, m_SoundCheckTime{SoundCheckTime}, m_SoundCheckDuration{SoundCheckDuration} {
    CheckConcertRules();
}

void Concert::CheckConcertRules() const {
    CheckTextField(m_MusicType, "MusicGenre");
    if (m_SoundCheckDuration == 0) {
        throw InvalideArg{"SoundCheckDuration must be greater than 0"};
    }
    if (m_SoundCheckTime + m_SoundCheckDuration > GetStartTime()) {
        throw InvalideArg{"the sound check must end before the concert starts [SoundCheckStart "
                            + std::to_string(m_SoundCheckTime) + " + SoundCheckDuration "
                            + std::to_string(m_SoundCheckDuration) + " > StartTime " + std::to_string(GetStartTime()) + "]"};
    }
}

void Concert::validate() const {
    Event::validate();
    CheckConcertRules();
}

std::unique_ptr<Event> Concert::clone() const { return std::make_unique<Concert>(*this); }

std::vector<std::string> Concert::getParameters() const {
    std::vector<std::string> Parameters = Event::getParameters();
    Parameters.insert(Parameters.end(), {"MusicGenre", "SoundCheckStart", "SoundCheckDuration"});
    return Parameters;
}

std::string Concert::getParameter(const std::string& name) const {
    if (name == "MusicGenre") { return m_MusicType; }
    if (name == "SoundCheckStart") { return MinutesToHour(m_SoundCheckTime); }
    if (name == "SoundCheckDuration") { return MinutesToHour(m_SoundCheckDuration); }
    return Event::getParameter(name);
}

bool Concert::setParameter(const std::string& name, const std::string& value) {
    if (name == "MusicGenre") {
        CheckTextField(value, name);
        m_MusicType = value;
    } else if (name == "SoundCheckStart") {
        m_SoundCheckTime = HourToMinutes(value, name);
    } else if (name == "SoundCheckDuration") {
        m_SoundCheckDuration = HourToMinutes(value, name);
    } else {
        return Event::setParameter(name, value);
    }
    return true;
}

void Concert::display() const {}

// The room is busy from the start of the sound check, not only during the show
std::size_t Concert::GetOccupiedStart() const { return m_SoundCheckTime; }

std::string Concert::GetType() const { return "CONCERT"; }

std::string Concert::GetExtraRawInfos() const {
    return ";" + m_MusicType + ";" + std::to_string(m_SoundCheckTime) + ";" + std::to_string(m_SoundCheckDuration);
}

std::string Concert::GetDetail() const {
    return m_MusicType + " - " + MinutesToHour(m_SoundCheckTime) + " - Phase de préparation technique : " + MinutesToHour(m_SoundCheckDuration); 
}
