#include <iostream>
#include "Room.hpp"

Room::Room(std::string name, int capacity) : m_Name{name}, m_Capacity{capacity} {}

void Room::describe(){std::cout << "Room [" << m_Name << "] have [" << m_Capacity << "] seats.";}