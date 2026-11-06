#include "Data.hpp"
#include "CustomError.hpp"
#include <filesystem>
#include <sstream>
#include "Room.hpp"

Data::Data(std::string filepath) : m_Filepath{filepath} {
    
}

bool Data::file_existe() {
    return std::filesystem::exists(m_Filepath);
}

void Data::load(App& app) {
    std::cout << "Lecture du fichier " << m_Filepath << "...\n";
    std::ifstream f(m_Filepath);

    std::string line;

    while (std::getline(f, line)) {
        if (!line.size() || line[0] == '#') {
            continue;
        }
        try {
            std::stringstream ss{line};
            std::string tag;
            std::getline(ss, tag, ';');
            if (tag == "ROOM") {
                std::string name; std::getline(ss, name, ';');
                int capacity; ss >> capacity;
                app.AddRoom(Room(name, capacity));
            } else if (tag == "EVENT") {
                std::cout << "Initialising a Event\n";
            } else if (tag == "BOOKING") {
                std::cout << "Initialising a Booking\n";
            } else {
                throw UnknownTypeError{"unknown item type: " + tag};
            }
        } catch (std::exception &e) {
            std::cerr << "Error : " << e.what() << "\n";
        }
    }
}
