#include "Event.hpp"

#include <vector>

Event::Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
             double Price, std::size_t StartTime, std::size_t NbSeats)
    : m_Name{Name}, m_Date{EventDate}, m_Duration{Duration},
      m_Price{Price}, m_StartTime{StartTime}, m_NbSeats{NbSeats} {}

void Event::RegisterBooking(std::unique_ptr<Booking> NewBooking) {
  m_Bookings.push_back(std::move(NewBooking));
}
