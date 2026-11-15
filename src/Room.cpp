#include <iostream>
#include <vector>
#include <tuple>
#include "Room.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

std::pair<std::string, std::size_t> RoomForm(bool Modified) {
    std::string tmp_name;
    while (tmp_name.empty()) {
        if (Modified) {
            std::string Result;
            std::cout << "Voulez vous modifier le nom de la salle [y or else]? : ";
            std::cin >> Result;
            if (Result != "y"){
                break;
            }
        }
        std::cout << "Quel est le nom de la salle ? : ";
        std::cin >> tmp_name;
        if (tmp_name.find(';') != std::string::npos) {
            std::cerr << "[Error] The name must not contain ';'.\n";
            tmp_name.clear();
        }
        std::cout << "\n";
    }

    std::size_t tmp_capacity = 0;
    while (tmp_capacity == 0) {
        if (Modified) {
            std::string Result;
            std::cout << "Voulez vous modifier la taille de votre salle ? [y or else]? : ";
            std::cin >> Result;
            if (Result != "y"){
                break;
            }
        }
        std::cout << "Quel est la capacité de votre salle ? : ";
        std::string Strtmp_capacity;
        std::cin >> Strtmp_capacity;
        tmp_capacity = ConvertToSizeT(Strtmp_capacity,"tmp_capacity");
        std::cout << "\n";
    }

    std::cout << "Le nom de votre salle est : " << tmp_name << "\n";
    std::cout << "La capacité est de  : " << tmp_capacity << "\n";
    std::cout << "\n";
    std::cout << "Cela est bon ? [y or else for no] : ";
    std::string result;
    std::cin >> result;
    
    if (result == "y"){
        return {tmp_name, tmp_capacity};
    }
    else {
        return {"", 0};
    }
}

Room::Room(const std::string& Name, std::size_t Capacity) : m_Name{Name}, m_Capacity{Capacity} {}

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

void Room::SetName(const std::string& NewName) {
    m_Name = NewName;
}

void Room::SetCapacity(const std::size_t& NewCapacity) {
    m_Capacity = NewCapacity;
}

void Room::CheckEvent(const Event& Candidate, const Event* Ignored) const {
    if (Candidate.GetNbSeats() > m_Capacity) {
        throw InvalideArg{"event [" + Candidate.GetName() + "] has " + std::to_string(Candidate.GetNbSeats())
                            + " seats but room [" + m_Name + "] has only " + std::to_string(m_Capacity)};
    }
    for (const std::unique_ptr<Event>& OtherEvent : m_Events) {
        if (OtherEvent.get() == Ignored) {
            continue;
        }
        const bool SameDate = OtherEvent->GetDate() == Candidate.GetDate();
        const bool Overlap = Candidate.GetOccupiedStart() < OtherEvent->GetOccupiedEnd()
                                && OtherEvent->GetOccupiedStart() < Candidate.GetOccupiedEnd();
        if (SameDate && Overlap) {
            throw InvalideArg{"event [" + Candidate.GetName() + "] overlaps with [" + OtherEvent->GetName()
                                + "] in room [" + m_Name + "] on " + Candidate.GetDate()};
        }
    }
}

void Room::RegisterEvent(std::unique_ptr<Event> NewEvent) {
    if (!NewEvent) {
        throw InvalideArg{"no event to register in room [" + m_Name + "]"};
    }
    CheckEvent(*NewEvent);
    m_Events.push_back(std::move(NewEvent));
}

void Room::ReplaceEvent(const Event* OldEvent, std::unique_ptr<Event> NewEvent) {
    if (!NewEvent) {
        throw InvalideArg{"no event to register in room [" + m_Name + "]"};
    }
    for (std::unique_ptr<Event>& EventPtr : m_Events) {
        if (EventPtr.get() == OldEvent) {
            CheckEvent(*NewEvent, OldEvent);
            EventPtr = std::move(NewEvent);
            return;
        }
    }
    throw InvalideArg{"event not found in room [" + m_Name + "]"};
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

Room& Room::operator=(const Room& Other) {
    if (this == &Other) { return *this; }
    m_Events.clear(); 
    m_Name = Other.m_Name;
    m_Capacity = Other.m_Capacity;

    for (const auto& event : Other.m_Events) {
        m_Events.push_back(event->Clone());
    }
    return *this;
}
