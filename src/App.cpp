#include "App.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"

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
    std::cout << "\033[33mProgramme\033[0m\n\n";
    

    for (const auto& RoomPtr : m_Rooms) {
        std::cout << "+---------------------------------------+""\n";
        std::cout << "Salle : " << RoomPtr->GetName() << " (" << RoomPtr->GetCapacity() << " places)\n";
        std::cout << "\n";

        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            std::cout << "+-------------------------------+""\n";
            std::cout << "\t" << EventPtr->GetDate();
            std::cout << "\tHeure : " << MinutesToHour(EventPtr->GetStartTime()) << "\n"; 

            std::cout << "  [" << EventPtr->GetType() << "] " ;
            std::cout << EventPtr->GetName();
            std::cout << "\t Siege : " << EventPtr->GetBookingCount()
                      << " / " << EventPtr->GetNbSeats() << "\n";
            std::cout << "\t" << EventPtr->GetDuration() << " min\n";
            

            std::cout << "\tPrix : " << EventPtr->GetPrice() << " EUR\n";
            std::cout << "\n";
        }
        std::cout << "+-------------------------------+""\n";
        std::cout << "\n";
        
    }
    std::cout << "+---------------------------------------+""\n";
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