#include "Event.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include <limits>
#include <cmath>
#include <exception>
#include <map>

Event::Event() : m_Duration{0}, m_Price{0}, m_StartTime{0}, m_NbSeats{0} {}

Event::Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats)
    : m_Name{Name}, m_Date{EventDate}, m_Duration{Duration},
        m_Price{Price}, m_StartTime{StartTime}, m_NbSeats{NbSeats} {
    CheckEventRules();
}

Event::Event(const Event& Other)
    : m_Name{Other.m_Name}, m_Date{Other.m_Date}, m_Duration{Other.m_Duration},
        m_Price{Other.m_Price}, m_StartTime{Other.m_StartTime}, m_NbSeats{Other.m_NbSeats} {
    for (const auto& BookingPtr : Other.m_Bookings) {
        m_Bookings.push_back(std::make_unique<Booking>(*BookingPtr));
    }
}

void Event::CheckEventRules() const {
    // Times are minutes since 00:00
    const std::size_t MinutesPerDay = 1440;

    CheckTextField(m_Name, "EventName");
    CheckDate(m_Date, "Date");
    if (m_StartTime >= MinutesPerDay) {
        throw InvalideArg{"StartTime must be lower than 1440 [" + std::to_string(m_StartTime) + "]"};
    }
    if (m_Duration == 0) {
        throw InvalideArg{"Duration must be greater than 0"};
    }
    if (m_StartTime + m_Duration > MinutesPerDay) {
        throw InvalideArg{"the event must end before midnight [StartTime " + std::to_string(m_StartTime)
                        + " + Duration " + std::to_string(m_Duration) + "]"};
    }
    if (m_NbSeats == 0) {
        throw InvalideArg{"SellableSeats must be greater than 0"};
    }
    if (m_NbSeats < m_Bookings.size()) {
        throw InvalideArg{"SellableSeats must not be lower than the " + std::to_string(m_Bookings.size())
                        + " bookings already made"};
    }
}

void Event::Validate() const {
    CheckEventRules();
}

std::vector<std::string> Event::GetParameters() const {
    return {"Name", "Date", "StartTime", "Duration", "Price", "SellableSeats"};
}

std::string Event::GetParameter(const std::string& Name) const {
    if (Name == "Name") { return m_Name; }
    if (Name == "Date") { return m_Date; }
    if (Name == "StartTime") { return MinutesToHour(m_StartTime); }
    if (Name == "Duration") { return MinutesToHour(m_Duration); }
    if (Name == "Price") {
        std::stringstream Price;
        Price << std::fixed << std::setprecision(2) << m_Price;
        return Price.str();
    }
    if (Name == "SellableSeats") { return std::to_string(m_NbSeats); }
    throw InvalideArg{"unknown parameter [" + Name + "]"};
}

bool Event::SetParameter(const std::string& Name, const std::string& Value) {
    if (Name == "Name") {
        CheckTextField(Value, Name);
        m_Name = Value;
    } else if (Name == "Date") {
        CheckDate(Value, Name);
        m_Date = Value;
    } else if (Name == "StartTime") {
        m_StartTime = HourToMinutes(Value, Name);
    } else if (Name == "Duration") {
        m_Duration = HourToMinutes(Value, Name);
    } else if (Name == "Price") {
        m_Price = ConvertToPrice(Value, Name);
    } else if (Name == "SellableSeats") {
        m_NbSeats = ConvertToSizeT(Value, Name);
    } else {
        return false;
    }
    return true;
}

bool Event::IsSavedAsMinutes(const std::string& Name) const {
    return Name == "StartTime" || Name == "Duration";
}

bool Event::SetSavedValue(const std::string& Name, const std::string& RawValue) {
    if (IsSavedAsMinutes(Name)) {
        return SetParameter(Name, MinutesToHour(ConvertToSizeT(RawValue, Name)));
    }
    return SetParameter(Name, RawValue);
}

Event& Event::operator=(const Event& Other) {
    if (this == &Other) { return *this; }
	m_Name = Other.m_Name;
	m_Date = Other.m_Date;
	m_Duration = Other.m_Duration;
	m_Price = Other.m_Price;
	m_StartTime = Other.m_StartTime;
	m_NbSeats = Other.m_NbSeats;

	m_Bookings.clear();
	for (const auto& booking : Other.m_Bookings) {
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

void Event::EventDisplay() const {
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
std::map<std::string, std::string> EventForm(const Event& Current, bool Modified) {
    std::map<std::string, std::string> NewValues;
    for (const std::string& Name : Current.GetParameters()) {
        const std::string CurrentValue = Current.GetParameter(Name);
        if (Modified) {
            std::string Choice;
            std::cout << "Voulez vous modifier " << Name << " [" << CurrentValue << "] ? [y or else for no] : ";
            std::cin >> Choice;
            if (Choice != "y") {
                continue;
            }
            // The answer was read with >>, its end of line is still waiting
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::string Value;
        while (Value.empty()) {
            std::cout << (Modified ? "Nouvelle valeur de " : "") << Name << " : ";
            std::getline(std::cin, Value);
        }
        if (!Modified || Value != CurrentValue) {
            NewValues[Name] = Value;
        }
        std::cout << "\n";
    }
    return NewValues;
}