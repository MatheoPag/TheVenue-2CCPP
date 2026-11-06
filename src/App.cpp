#include "App.hpp"
#include "CustomError.hpp"

void App::run() {
    this->showMenu();
}

void App::showMenu() {
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t1. Afficher le programme\n"
    << "\t2. Réserver une place\n"
    << "\t3. Administration\n"
    << "\t4. Quitter\n"
    << "\n";

    std::string Choice;

    do {
        std::cout << "Votre choix : ";
        std::cin >> Choice;
        try {
            if (Choice != "1" && Choice != "2" &&
                Choice != "3" && Choice != "4") {
                throw InvalideArg("Choix invalide.");
            }
        } catch (const InvalideArg& e) {
            std::cerr << e.what() << "\n";
        }
    } while (Choice != "1" && Choice != "2" && Choice != "3" && Choice != "4");


}

void App::showProgramme() {
    
}

void App::bookSeats() {

}

void App::adminMenu() {

}

void App::manageRooms() {

}

void App::manageEvents() {

}

bool App::validateEvent(const Event& candidate, int excludeId) {

}

void App::showAnalysis() {

}

