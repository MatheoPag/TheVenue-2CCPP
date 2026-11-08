#include <iostream>
#include "Booking.hpp"

Booking::Booking(const std::string &firstname, const std::string &lastname) 
    : m_FirstName{firstname}, m_LastName{lastname} {}

const std::string Booking::GetName() const {return m_FirstName + " " + m_LastName;}

void Booking::Describe() const {std::cout << "\t\t\tBooking [" << GetName() << "]\n";}

std::string Booking::GetRawInfos(const std::string& EventName) const {
    return "BOOKING;" + m_FirstName + ";" + m_LastName + ";" + EventName + "\n";
}