#include "Concert.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

Concert::Concert() : Event{}, m_SoundCheckTime{0}, m_SoundCheckDuration{0} {}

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

void Concert::Validate() const {
    Event::Validate();
    CheckConcertRules();
}

std::unique_ptr<Event> Concert::Clone() const { return std::make_unique<Concert>(*this); }

std::vector<std::string> Concert::GetParameters() const {
    std::vector<std::string> Parameters = Event::GetParameters();
    Parameters.insert(Parameters.end(), {"MusicGenre", "SoundCheckStart", "SoundCheckDuration"});
    return Parameters;
}

std::string Concert::GetParameter(const std::string& Name) const {
    if (Name == "MusicGenre") { return m_MusicType; }
    if (Name == "SoundCheckStart") { return MinutesToHour(m_SoundCheckTime); }
    if (Name == "SoundCheckDuration") { return MinutesToHour(m_SoundCheckDuration); }
    return Event::GetParameter(Name);
}

bool Concert::SetParameter(const std::string& Name, const std::string& Value) {
    if (Name == "MusicGenre") {
        CheckTextField(Value, Name);
        m_MusicType = Value;
    } else if (Name == "SoundCheckStart") {
        m_SoundCheckTime = HourToMinutes(Value, Name);
    } else if (Name == "SoundCheckDuration") {
        m_SoundCheckDuration = HourToMinutes(Value, Name);
    } else {
        return Event::SetParameter(Name, Value);
    }
    return true;
}

bool Concert::IsSavedAsMinutes(const std::string& Name) const {
    return Name == "SoundCheckStart" || Name == "SoundCheckDuration" || Event::IsSavedAsMinutes(Name);
}

void Concert::Display() const {}

// The room is busy from the start of the sound check, not only during the show
std::size_t Concert::GetOccupiedStart() const { return m_SoundCheckTime; }

std::string Concert::GetType() const { return "CONCERT"; }

std::string Concert::GetExtraRawInfos() const {
    return ";" + m_MusicType + ";" + std::to_string(m_SoundCheckTime) + ";" + std::to_string(m_SoundCheckDuration);
}

std::string Concert::GetDetail() const {
    return m_MusicType + " - " + MinutesToHour(m_SoundCheckTime) + " - Phase de préparation technique : " + MinutesToHour(m_SoundCheckDuration); 
}
