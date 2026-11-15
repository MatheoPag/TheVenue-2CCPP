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
        // Empty event, filled with SetParameter by the creation form then checked with Validate()
        Event();
        Event(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats);
        // Deep copy of the bookings, used by Clone()
        Event(const Event& Other);
        virtual std::string GetExtraRawInfos() const = 0;
        
    public:
        Event& operator=(const Event& Other);
        // Minute from which the room is busy: a kind with a set-up time (sound check...) overrides it
        virtual std::size_t GetOccupiedStart() const;
        // Minute at which the room is free again
        std::size_t GetOccupiedEnd() const;
        void EventDisplay() const;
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
        virtual void Validate() const;
        virtual std::unique_ptr<Event> Clone() const = 0;
        virtual std::vector<std::string> GetParameters() const;
        virtual std::string GetParameter(const std::string& Name) const;
        virtual bool SetParameter(const std::string& Name, const std::string& Value);
        virtual bool IsSavedAsMinutes(const std::string& Name) const;
        bool SetSavedValue(const std::string& Name, const std::string& RawValue);
        virtual void Display() const = 0;
        virtual std::string GetType() const = 0;
        std::string GetRawInfos(const std::string& RoomName) const;

        // full
        virtual std::string GetDetail() const = 0;


};

std::map<std::string, std::string> EventForm(const Event& Current, bool Modified);

// One empty event per kind the application knows. A new kind is added here.
std::vector<std::unique_ptr<Event>> GetEventTypes();
