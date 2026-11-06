#include "Concert.hpp"

Concert::Concert(int Id, const std::string& Name, const Date& EventDate, int Duration,
                 double Price, const Time& StartTime, int RoomId, int NbSeats,
                 const std::string& MusicType, const Time& SoundCheckTime, int SoundCheckDuration)
    : Event{Id, Name, EventDate, Duration, Price, StartTime, RoomId, NbSeats},
      m_MusicType{MusicType}, m_SoundCheckTime{SoundCheckTime}, m_SoundCheckDuration{SoundCheckDuration} {}

// TODO: placeholder bodies, the real logic comes later
bool Concert::validate() const { return false; }

std::unique_ptr<Event> Concert::clone() const { return nullptr; }

std::vector<std::string> Concert::getParameters() const { return {}; }

bool Concert::setParameter(const std::string&, const std::string&) { return false; }

void Concert::display() const {}
