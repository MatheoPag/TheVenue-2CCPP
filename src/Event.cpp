#include "Event.hpp"

Event::Event(int Id, const std::string& Name, const Date& EventDate, int Duration,
             double Price, const Time& StartTime, int RoomId, int NbSeats)
    : m_Id{Id}, m_Name{Name}, m_Date{EventDate}, m_Duration{Duration},
      m_Price{Price}, m_StartTime{StartTime}, m_RoomId{RoomId}, m_NbSeats{NbSeats} {}
