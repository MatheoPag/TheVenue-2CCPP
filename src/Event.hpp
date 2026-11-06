#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Booking.hpp"
#include "Date.hpp"
#include "Time.hpp"

class Event {
    private:
        int m_Id;
        std::string m_Name;
        Date m_Date;
        int m_Duration;
        double m_Price;
        Time m_StartTime;
        int m_RoomId;
        int m_NbSeats;
        std::vector<std::unique_ptr<Booking>> m_Bookings;

    protected:
        Event(int Id, const std::string& Name, const Date& EventDate, int Duration,
              double Price, const Time& StartTime, int RoomId, int NbSeats);

    public:
        virtual ~Event() = default;

        virtual bool validate() const = 0;
        virtual std::unique_ptr<Event> clone() const = 0;
        virtual std::vector<std::string> getParameters() const = 0;
        virtual bool setParameter(const std::string& name, const std::string& value) = 0;
        virtual void display() const = 0;
};
