#pragma once

#include <memory>
#include <string>
#include <vector>
#include <map>

#include "Event.hpp"

class Room {
    private:
        std::string m_Name;
        std::size_t m_Capacity;
        std::vector<std::unique_ptr<Event>> m_Events;
    public:
        Room(const std::string& name, std::size_t capacity);
        void Describe() const;
        void CheckEvent(const Event& Candidate, const Event* Ignored = nullptr) const;
        void RegisterEvent(std::unique_ptr<Event> NewEvent);
        void ReplaceEvent(const Event* OldEvent, std::unique_ptr<Event> NewEvent);
        std::string GetRawInfos() const;
        const std::string& GetName() const;
        int GetCapacity() const;
        const std::vector<std::unique_ptr<Event>>& GetEvents() const;
        void SetName(const std::string& NewName);
        void SetCapacity(const std::size_t& NewCapacity);
        Room& operator=(const Room& other);
};

std::pair<std::string, std::size_t> RoomForm (bool modified);