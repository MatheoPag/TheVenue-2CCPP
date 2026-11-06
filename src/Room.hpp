#pragma once

#include <string>

class Room {
    private:
        std::string m_Name;
        int m_Capacity;
    public:
        Room(std::string name, int capacity);
        void describe();
};
