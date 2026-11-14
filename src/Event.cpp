#include "Event.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>
#include <vector>

Event::Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
              double Price, std::size_t StartTime, std::size_t NbSeats)
    : m_Name{Name}, m_Date{EventDate}, m_Duration{Duration},
      	m_Price{Price}, m_StartTime{StartTime}, m_NbSeats{NbSeats} {
  	// Times are minutes since 00:00
  	const std::size_t MinutesPerDay = 1440;

	CheckTextField(Name, "EventName");
	CheckDate(EventDate, "Date");
  	if (StartTime >= MinutesPerDay) {
    	throw InvalideArg{"StartTime must be lower than 1440 [" + std::to_string(StartTime) + "]"};
  	}
  	if (Duration == 0) {
    	throw InvalideArg{"Duration must be greater than 0"};
  	}
	// Room::RegisterEvent only compares events of the same date, so an event must end before midnight
	if (StartTime + Duration > MinutesPerDay) {
		throw InvalideArg{"the event must end before midnight [StartTime " + std::to_string(StartTime)
						+ " + Duration " + std::to_string(Duration) + "]"};
	}
	if (NbSeats == 0) {
		throw InvalideArg{"SellableSeats must be greater than 0"};
	}
}

Event& Event::operator=(const Event& other) {
    if (this == &other) { return *this; }
	m_Name = other.m_Name;
	m_Date = other.m_Date;
	m_Duration = other.m_Duration;
	m_Price = other.m_Price;
	m_StartTime = other.m_StartTime;
	m_NbSeats = other.m_NbSeats;

	m_Bookings.clear();
	for (const auto& booking : other.m_Bookings) {
        m_Bookings.push_back(std::make_unique<Booking>(*booking));
    }
	return *this;
}

const std::string& Event::GetName() const { return m_Name; }

const std::string& Event::GetDate() const { return m_Date; }

std::size_t Event::GetNbSeats() const { return m_NbSeats; }

std::size_t Event::GetOccupiedStart() const { return m_StartTime; }

std::size_t Event::GetOccupiedEnd() const { return m_StartTime + m_Duration; }

void Event::RegisterBooking(std::unique_ptr<Booking> NewBooking) {
	if (!NewBooking) {
		throw BookingError{"no booking to register for event [" + m_Name + "]"};
	}
	if (GetBookingCount() >= GetNbSeats()) {
		throw BookingError{"event [" + m_Name + "] is full"};
	}
	m_Bookings.push_back(std::move(NewBooking));
}

void Event::Describe() const {
	std::cout << "\t\tEvent [" << m_Name << "] the [" << m_Date << "] at [" << m_StartTime << "] for [" << m_Duration
				<< "] min, [" << m_Price << "] euros, [" << m_NbSeats << "] seats and [" << m_Bookings.size() << "] bookings.\n";
	for (const auto& BookingPtr : m_Bookings) {
		BookingPtr->Describe();
	}
}

std::size_t Event::GetStartTime() const {
  	return m_StartTime; 
}
double Event::GetPrice() const {
  	return m_Price; 
}

std::size_t Event::GetBookingCount() const {
  	return m_Bookings.size(); 
}

void Event::eventDisplay() const {
    std::cout << m_Date << " " << m_StartTime << "\n";
    std::cout << "  " << m_Name << "   " << m_Price << " EUR\n";
    std::cout << "  " << m_Bookings.size() << " / " << m_NbSeats << " seats\n";
}

std::size_t Event::GetDuration() const {
    return m_Duration;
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
