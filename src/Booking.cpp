#include "Booking.hpp"

Booking::Booking(const std::string &firstname, const std::string &lastname) 
    : m_FirstName{firstname}, m_LastName{lastname} {}

const std::string Booking::GetName() const {return m_FirstName + " " + m_LastName;}