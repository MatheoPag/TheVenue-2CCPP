#include <iostream>
#include <vector>
#include <tuple>
#include "Room.hpp"
#include "Utils.hpp"

std::pair<std::string, int> RoomForm() {
    std::string RoomName;
    while (RoomName.empty()) {
        std::cout << "Quel est le nom de votre salle ? : ";
        std::cin >> RoomName;
        if (RoomName.find(';') != std::string::npos) {
            std::cerr << "[Error] The name must not contain ';'.\n";
            RoomName.clear();
        } 
    };
    int Capacity = 0;
    while (Capacity == 0) {
        std::cout << "Quel est la capacité de votre salle ? : ";
        std::string RoomCapacity;
        std::cin >> RoomCapacity;
        Capacity = ConvertInputToInt(RoomCapacity);
    }

    return std::make_pair(RoomName, Capacity);
}

Room::Room(std::string name, int capacity) : m_Name{name}, m_Capacity{capacity} {}

void Room::Describe() const {
    std::cout << "\tRoom [" << m_Name << "] have [" << m_Capacity 
              << "] seats and [" << m_Events.size() << "] events.\n";
    for (const auto& EventPtr : m_Events) {
        EventPtr->Describe();
    }
}

const std::string& Room::GetName() const { 
    return m_Name; 
}
int Room::GetCapacity() const { 
    return m_Capacity; 
}
const std::vector<std::unique_ptr<Event>>& Room::GetEvents() const { 
    return m_Events; 
}


void Room::RegisterEvent(std::unique_ptr<Event> NewEvent) {
    m_Events.push_back(std::move(NewEvent));
}

std::string Room::GetRawInfos() const {
    std::string RawInfos = "ROOM;" + m_Name + ";" + std::to_string(m_Capacity) + "\n";
    for (const std::unique_ptr<Event> &EventPtr : m_Events) {
        if (!EventPtr) {
            continue;
        }
        RawInfos += EventPtr->GetRawInfos(m_Name);
    }
    return RawInfos;
}