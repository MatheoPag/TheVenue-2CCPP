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