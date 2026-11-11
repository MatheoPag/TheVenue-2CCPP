#include "App.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include <algorithm>

void App::logoAffichage(){
        std::cout << "+-------------------------------------------------------------------------------------+""\n";
        std::cout << "\n";
    std::cout << "+-------------+  +---+    +---+   +----------+""\n";
    std::cout << "|             |  |   |    |   |   |          |""\n";
    std::cout << "+----+   +----+  |   |    |   |   |  --------+""\n";
    std::cout << "     |   |       |   |    |   |   |  |""\n";
    std::cout << "     |   |       |   [====]   |   |  [===]""\n";
    std::cout << "     |   |       |   |    |   |   |  |""\n";
    std::cout << "     |   |       |   |    |   |   |  --------+""\n";
    std::cout << "     |   |       |   |    |   |   |          |""\n";
    std::cout << "     +---+       +---+    +---+   +----------+""\n";
        std::cout << "\n";
    std::cout << "+---+           +---+   +--------+    +----+     +--+   +--+    +--+  +--------+""\n";
    std::cout << " \\  \\           /  /    |        |    |     \\    |  |   |  |    |  |  |        |""\n";
    std::cout << "  |  |         |  |     |  ------+    |  |\\  |   |  |   |  |    |  |  |  ------+""\n";
    std::cout << "   \\  \\       /  /      |  |          |  | |  \\  |  |   |  |    |  |  |  |""\n";
    std::cout << "    |  |     |  |       |  [===]      |  |  \\  \\ |  |   |  |    |  |  |  [===]  ""\n";
    std::cout << "     \\  \\   /  /        |  |          |  |   |  ||  |   |  |    |  |  |  |""\n";
    std::cout << "      |  +-+  |         |  ------+    |  |    \\  |  |   |  +----+  |  |  ------+""\n";
    std::cout << "       \\     /          |        |    |  |     \\    |   |          |  |        |""\n";
    std::cout << "        +---+           +--------+    +--+      +---+   +----------+  +--------+""\n";
        std::cout << "\n";
        std::cout << "+-------------------------------------------------------------------------------------+""\n";

        std::cout << "\n";
    std::cout << "\t\t\t\t\033[33mBienvenue sur THE VENUS.\033[0m \n";
}

void App::run() {
    this->Describe();
    this->logoAffichage();
    while (m_Running) {
        this->showMenu();
    }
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
    int IntChoice = 0;
    while (IntChoice == 0) {
        std::cout << "Votre choix : ";
        std::cin >> Choice;
        IntChoice = ConvertInputToInt(Choice, 4);
    };

    switch (IntChoice) {
        case 1:
            this->showProgramme();
            break;
        case 2 :
            this->bookSeats();
            break;
        case 3 :
            this->adminMenu();
            break;
        case 4 :
            std::cout << "Au revoir !";
            m_Running = false;
            break;
        default:
            break;
    }
}

std::string App::MinutesToHour(std::size_t Minutes) {
    std::size_t Heures = Minutes / 60;
    std::size_t Min = Minutes % 60;

    std::string Result = std::to_string(Heures) + "h";

    if (Min < 10) {
        Result += "0";
    }
    Result += std::to_string(Min);

    return Result;
}

void App::showProgramme() {
    struct Entry {
        const Room* Salle;
        const Event* Evt;
    };
    std::vector<Entry> Entries;

    // récupération des event
    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Entries.push_back({RoomPtr.get(), EventPtr.get()});
        }
    }

    // tri
    std::sort(Entries.begin(), Entries.end(), [](const Entry& A, const Entry& B) {
        if (A.Evt->GetDate() != B.Evt->GetDate()) {
            return A.Evt->GetDate() < B.Evt->GetDate();
        }
        return A.Evt->GetStartTime() < B.Evt->GetStartTime();
    });

    // Afficahge (manque les couleurs)
    std::cout << "Programme\n\n";
    for (const auto& E : Entries) {
        std::cout << E.Evt->GetDate() << " " << MinutesToHour(E.Evt->GetStartTime())
                  << "   " << E.Salle->GetName() << "\n";
        std::cout << "  [" << E.Evt->GetType() << "] " << E.Evt->GetName() << "\n";
        std::cout << "  Duree : " << MinutesToHour(E.Evt->GetDuration()) << "\n";
        std::cout << "  Prix : " << E.Evt->GetPrice() << " EUR\n";
        std::cout << "  Places : " << E.Evt->GetBookingCount()
                  << " / " << E.Evt->GetNbSeats() << "\n\n";
    }
}





void App::bookSeats() {
    std::cout << "Réserver une place - " << "X" << " événement du " << "A" << " au " << "B" << "\n";
    std::cout << "[Liste des événements]" << "\n";
    std::cout << "Choisissez un événement : " << "\n";
}

void App::adminMenu() {
    std::cout << "\033[33mMenu ADMIN\033[0m" << "\n";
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

void App::AddRoom(std::unique_ptr<Room> NewRoom) {
    m_Rooms.push_back(std::move(NewRoom));
}

void App::Describe() const {
    std::cout << "App have [" << m_Rooms.size() << "] rooms.\n";
    for (const auto& RoomPtr : m_Rooms) {
        RoomPtr->Describe();
    }
}

const std::vector<std::unique_ptr<Room>>& App::GetRooms() const {
    return m_Rooms;
}