#include "Data.hpp"
#include "CustomError.hpp"
#include <filesystem>
#include <sstream>

Data::Data(std::string filepath) : m_Filepath{filepath} {
    
}

bool Data::file_existe() {
    return std::filesystem::exists(m_Filepath);
}

void Data::load(App& app) {
    std::cout << "Lecture du fichier" << m_Filepath << "...\n";
    std::ifstream f(m_Filepath);

    std::string line;

    while (std::getline(f, line)) {
        if (!line.size() || line[0] == '#') {
            std::cout << "Pass : ligne vide ou commentaire\n";
            continue;
        }
        std::cout<< "Ligne : " << line <<"\n";
        try {
            std::stringstream ss{line};
            std::string tag;
            std::getline(ss, tag, ';');
            std::cout << tag;
        } catch (std::exception &e) {
            std::cerr << "Error : " << e.what() << "\n";
        }
    }
}
