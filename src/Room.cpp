#include <iostream>
#include <vector>
#include "Room.hpp"

Room::Room(std::string name, int capacity) : m_Name{name}, m_Capacity{capacity} {}

void Room::Describe() const {
  std::cout << "\tRoom [" << m_Name << "] have [" << m_Capacity << "] seats and [" << m_Events.size() << "] events.\n";
  for (const auto& EventPtr : m_Events) {
    EventPtr->Describe();
  }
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