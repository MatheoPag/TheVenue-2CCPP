#include "App.hpp"
#include "CustomError.hpp"

void App::run() {
    this->showMenu();
}

void App::showMenu() {
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Afficher le programme\n"
    << "\t\033[36m2.\033[0m Réserver une place\n"
    << "\t\033[36m3.\033[0m Administration\n"
    << "\t\033[36m4.\033[0m Quitter\n"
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

    switch (Choice[0]) {
        case '1' :
            this->showProgramme();
            break;
        case '2' :
            break;
        case '3' :
            break;
        case '4' :
            break;
        default:
            break;
    }

}

void App::showProgramme() {
    std::cout << "Programme - " << "X" << " evenements du " << "A" << " au " << "B" << "\033[0m\n";
}

void App::bookSeats() {

}

void App::adminMenu() {

}

void App::manageRooms() {

}

void App::manageEvents() {

}

bool App::validateEvent(const Event&, int) {
    return false;
}

void App::showAnalysis() {

}

