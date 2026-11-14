#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Booking.hpp"
#include <cstddef>
#include <map>

class Event {
    private:
        std::string m_Name;
        std::string m_Date;
        std::size_t m_Duration;
        double m_Price;
        std::size_t m_StartTime;
        std::size_t m_NbSeats;
        std::vector<std::unique_ptr<Booking>> m_Bookings;
        void CheckEventRules() const;
    
    protected:
        Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats);
        // Deep copy of the bookings, used by clone()
        Event(const Event& other);
        virtual std::string GetExtraRawInfos() const = 0;
        
    public:
        Event& operator=(const Event& other);
        // Minute from which the room is busy: a kind with a set-up time (sound check...) overrides it
        virtual std::size_t GetOccupiedStart() const;
        // Minute at which the room is free again
        std::size_t GetOccupiedEnd() const;
        void eventDisplay() const;
        std::size_t GetDuration() const;
        const std::string& GetName() const;
        const std::string& GetDate() const;
        std::size_t GetStartTime() const;
        double GetPrice() const;
        std::size_t GetNbSeats() const;
        std::size_t GetBookingCount() const;

        void RegisterBooking(std::unique_ptr<Booking> NewBooking);
        void Describe() const;
        virtual ~Event() = default;
        virtual void validate() const;
        virtual std::unique_ptr<Event> clone() const = 0;
        virtual std::vector<std::string> getParameters() const;
        virtual std::string getParameter(const std::string& name) const;
        virtual bool setParameter(const std::string& name, const std::string& value);
        virtual void display() const = 0;
        virtual std::string GetType() const = 0;
        std::string GetRawInfos(const std::string& RoomName) const;

        // full
        virtual std::string GetDetail() const = 0;


};

std::map<std::string, std::string> EventForm(const Event& Current);
