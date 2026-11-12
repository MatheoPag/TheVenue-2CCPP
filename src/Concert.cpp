#include "Concert.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

Concert::Concert(const std::string& Name, const std::string& EventDate, std::size_t Duration,
                double Price, std::size_t StartTime, std::size_t NbSeats,
                const std::string& MusicType, std::size_t SoundCheckTime, std::size_t SoundCheckDuration)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
        m_MusicType{MusicType}, m_SoundCheckTime{SoundCheckTime}, m_SoundCheckDuration{SoundCheckDuration} {
    CheckTextField(MusicType, "MusicGenre");
    if (SoundCheckDuration == 0) {
        throw InvalideArg{"SoundCheckDuration must be greater than 0"};
    }
    if (SoundCheckTime + SoundCheckDuration > StartTime) {
        throw InvalideArg{"the sound check must end before the concert starts [SoundCheckStart "
                            + std::to_string(SoundCheckTime) + " + SoundCheckDuration "
                            + std::to_string(SoundCheckDuration) + " > StartTime " + std::to_string(StartTime) + "]"};
    }
}

// TODO: placeholder bodies, the real logic comes later
bool Concert::validate() const { return false; }

std::unique_ptr<Event> Concert::clone() const { return nullptr; }

std::vector<std::string> Concert::getParameters() const { return {}; }

bool Concert::setParameter(const std::string&, const std::string&) { return false; }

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
