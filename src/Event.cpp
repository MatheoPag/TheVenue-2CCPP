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
std::pair<bool, std::map<std::string, std::string>> EventForm(bool modified) {
    std::string tmp_name;
    while (tmp_name.empty()) {
        std::string ResultChoiceName;
        if (modified) {
            std::cout << "Voulez vous modifier le nom de l'evenement [y or else for no]? : ";
            std::cin >> ResultChoiceName;
        }
        if (ResultChoiceName == "y" || !modified) {
            std::cout << "Quel est le nom de l'evenement ? : ";
            std::cin >> tmp_name;
            if (tmp_name.find(';') != std::string::npos) {
                std::cerr << "[Error] The name must not contain ';'.\n";
                tmp_name.clear();
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::string tmp_date;
    while (tmp_date.empty()) {
        std::string ResultChoiceDate;
        if (modified) {
            std::cout << "Voulez vous modifier la date de l'evenement [y or else for no]? : ";
            std::cin >> ResultChoiceDate;
        }
        if (ResultChoiceDate == "y" || !modified) {
            std::cout << "Quelle est la date de l'evenement ? : ";
            std::cin >> tmp_date;
            if (tmp_date.find(';') != std::string::npos) {
                std::cerr << "[Error] The date must not contain ';'.\n";
                tmp_date.clear();
            } else {
                try {
                    CheckDate(tmp_date, "Date");
                } catch (const InvalideArg&) {
                    std::cerr << "[Error] Invalid date.\n";
                    tmp_date.clear();
                }
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::string tmp_duration;
    while (tmp_duration.empty()) {
        std::string ResultChoiceDuration;
        if (modified) {
            std::cout << "Voulez vous modifier la duree de l'evenement [y or else for no]? : ";
            std::cin >> ResultChoiceDuration;
        }
        if (ResultChoiceDuration == "y" || !modified) {
            std::cout << "Quelle est la duree de l'evenement en minutes ? : ";
            std::cin >> tmp_duration;
            if (tmp_duration.find(';') != std::string::npos) {
                std::cerr << "[Error] The duration must not contain ';'.\n";
                tmp_duration.clear();
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::string tmp_price;
    while (tmp_price.empty()) {
        std::string ResultChoicePrice;
        if (modified) {
            std::cout << "Voulez vous modifier le prix de l'evenement [y or else for no]? : ";
            std::cin >> ResultChoicePrice;
        }
        if (ResultChoicePrice == "y" || !modified) {
            std::cout << "Quel est le prix de l'evenement ? : ";
            std::cin >> tmp_price;
            if (tmp_price.find(';') != std::string::npos) {
                std::cerr << "[Error] The price must not contain ';'.\n";
                tmp_price.clear();
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::string tmp_startTime;
    while (tmp_startTime.empty()) {
        std::string ResultChoiceStartTime;
        if (modified) {
            std::cout << "Voulez vous modifier l'heure de debut de l'evenement [y or else for no]? : ";
            std::cin >> ResultChoiceStartTime;
        }
        if (ResultChoiceStartTime == "y" || !modified) {
            std::cout << "Quelle est l'heure de debut en minutes depuis minuit ? : ";
            std::cin >> tmp_startTime;
            if (tmp_startTime.find(';') != std::string::npos) {
                std::cerr << "[Error] The start time must not contain ';'.\n";
                tmp_startTime.clear();
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::string tmp_nbSeats;
    while (tmp_nbSeats.empty()) {
        std::string ResultChoiceNbSeats;
        if (modified) {
            std::cout << "Voulez vous modifier le nombre de places [y or else for no]? : ";
            std::cin >> ResultChoiceNbSeats;
        }
        if (ResultChoiceNbSeats == "y" || !modified) {
            std::cout << "Quel est le nombre de places ? : ";
            std::cin >> tmp_nbSeats;
            if (tmp_nbSeats.find(';') != std::string::npos) {
                std::cerr << "[Error] The number of seats must not contain ';'.\n";
                tmp_nbSeats.clear();
            }
            std::cout << "\n";
        } else {
            break;
        }
    }

    std::map<std::string, std::string> infos;
    if (!tmp_name.empty()) infos["name"] = tmp_name;
    if (!tmp_date.empty()) infos["date"] = tmp_date;
    if (!tmp_duration.empty()) infos["duration"] = tmp_duration;
    if (!tmp_price.empty()) infos["price"] = tmp_price;
    if (!tmp_startTime.empty()) infos["startTime"] = tmp_startTime;
    if (!tmp_nbSeats.empty()) infos["nbSeats"] = tmp_nbSeats;

    for (const auto& info : infos) {
        std::cout << info.first << " : " << info.second << "\n";
    }

    std::string result;
    while (result != "y" && result != "n") {
        std::cout << "\nCela est bon ? [y or n] : ";
        std::cin >> result;
    }

    if (result == "y") {
        return {true, infos};
    }
    return {false, {}};
}