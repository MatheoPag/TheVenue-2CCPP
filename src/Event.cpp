#include "Event.hpp"
#include <sstream> 
#include <iomanip>
#include <iostream>
#include <vector>

Event::Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
             double Price, std::size_t StartTime, std::size_t NbSeats)
    : m_Name{Name}, m_Date{EventDate}, m_Duration{Duration},
      m_Price{Price}, m_StartTime{StartTime}, m_NbSeats{NbSeats} {}

std::size_t Event::GetOccupiedStart() const { return m_StartTime; }

std::size_t Event::GetOccupiedEnd() const { return m_StartTime + m_Duration; }

void Event::RegisterBooking(std::unique_ptr<Booking> NewBooking) {
  m_Bookings.push_back(std::move(NewBooking));
}

void Event::Describe() const {
  std::cout << "\t\tEvent [" << m_Name << "] the [" << m_Date << "] at [" << m_StartTime << "] for [" << m_Duration
            << "] min, [" << m_Price << "] euros, [" << m_NbSeats << "] seats and [" << m_Bookings.size() << "] bookings.\n";
  for (const auto& BookingPtr : m_Bookings) {
    BookingPtr->Describe();
  }
}

std::string Event::GetRawInfos(const std::string& RoomName) const {
  std::stringstream Line;
  Line << "EVENT;" << GetType() << ";" << RoomName << ";" << m_Name << ";" << m_Date << ";"
       << m_StartTime << ";" << m_Duration << ";"
       << std::fixed << std::setprecision(2) << m_Price << ";" << m_NbSeats
       << GetExtraRawInfos() << "\n";
  for (const auto& BookingPtr : m_Bookings) {
    if (!BookingPtr) {
      continue;
    }
    Line << BookingPtr->GetRawInfos(m_Name);
  }
  return Line.str();
}