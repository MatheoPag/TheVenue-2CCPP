#include <iostream>
#include "Booking.hpp"
#include "Utils.hpp"


Booking::Booking(const std::string &Firstname, const std::string &Lastname) 
    : m_FirstName{Firstname}, m_LastName{Lastname} {};

Booking& Booking::operator=(const Booking& Other) {
    if (this == &Other) { return *this; }
    m_FirstName = Other.m_FirstName;
    m_LastName = Other.m_LastName;
    return *this;
}

const std::string Booking::GetName() const {return m_FirstName + " " + m_LastName;}

void Booking::Describe() const {std::cout << "\t\t\tBooking [" << GetName() << "]\n";}

std::string Booking::GetRawInfos(const std::string& EventName) const {
    return "BOOKING;" + m_FirstName + ";" + m_LastName + ";" + EventName + "\n";
}

std::tuple<int, std::string, std::string> BookingForm(const std::vector<std::pair<Room*,Event*>>& ProgrammeList) {
    int EventIndex = 0;
    while (EventIndex == 0) {
        std::cout << "Quel événement voulez-vous réserver ? ";
        std::string StrEventIndex;
        std::cin >> StrEventIndex;
        EventIndex = ConvertInputToInt(StrEventIndex, ProgrammeList.size());
    }

    std::string FirstName;
    while (FirstName.empty()) {
        std::cout << "Prénom : ";
        std::cin >> FirstName;
        if (FirstName.find(';') != std::string::npos) {
            std::cerr << "[Error] The name must not contain ';'.\n";
            FirstName.clear();
        }
    }

    std::string LastName;
    while (LastName.empty()) {
        std::cout << "Nom : ";
        std::cin >> LastName;
        if (LastName.find(';') != std::string::npos) {
            std::cerr << "[Error] The name must not contain ';'.\n";
            LastName.clear();
        }
    }
    return {EventIndex, FirstName, LastName};
}