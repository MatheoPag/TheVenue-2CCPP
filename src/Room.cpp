#include <iostream>
#include <vector>
#include "Room.hpp"

Room::Room(std::string name, int capacity) : m_Name{name}, m_Capacity{capacity} {}

void Room::describe(){std::cout << "Room [" << m_Name << "] have [" << m_Capacity << "] seats.";}

void Room::RegisterEvent(std::unique_ptr<Event> NewEvent) {
  m_Events.push_back(std::move(NewEvent));
}