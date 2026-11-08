#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Room {
    private:
        std::string m_Name;
        int m_Capacity;
        std::vector<std::unique_ptr<Event>> m_Events;
    public:
        Room(std::string name, int capacity);
        void Describe() const;
        void RegisterEvent(std::unique_ptr<Event> NewEvent);
        std::string GetRawInfos() const;
        const std::string& GetName() const;
        int GetCapacity() const;
        const std::vector<std::unique_ptr<Event>>& GetEvents() const;
};

std::pair<std::string, int> RoomForm();