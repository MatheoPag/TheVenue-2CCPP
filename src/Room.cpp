#include <iostream>
#include <vector>
#include <tuple>
#include "Room.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

std::pair<std::string, int> RoomForm() {
    std::string RoomName;
    while (RoomName.empty()) {
        std::cout << "Quel est le nom de votre salle ? : ";
        std::cin >> RoomName;
        try {
            CheckTextField(RoomName, "RoomName");
        } catch (const InvalideArg& Error) {
            std::cerr << "[Error] " << Error.what() << "\n";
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

Room::Room(const std::string& name, std::size_t capacity) : m_Name{name}, m_Capacity{capacity} {}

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
    if (!NewEvent) {
        throw InvalideArg{"no event to register in room [" + m_Name + "]"};
    }
    if (NewEvent->GetNbSeats() > m_Capacity) {
        throw InvalideArg{"event [" + NewEvent->GetName() + "] has " + std::to_string(NewEvent->GetNbSeats())
                            + " seats but room [" + m_Name + "] has only " + std::to_string(m_Capacity)};
    }
    for (const std::unique_ptr<Event>& OtherEvent : m_Events) {
        const bool SameDate = OtherEvent->GetDate() == NewEvent->GetDate();
        // Two time ranges overlap when each one starts before the other one ends
        const bool Overlap = NewEvent->GetOccupiedStart() < OtherEvent->GetOccupiedEnd()
                                && OtherEvent->GetOccupiedStart() < NewEvent->GetOccupiedEnd();
        if (SameDate && Overlap) {
            throw InvalideArg{"event [" + NewEvent->GetName() + "] overlaps with [" + OtherEvent->GetName()
                                + "] in room [" + m_Name + "] on " + NewEvent->GetDate()};
        }
    }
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