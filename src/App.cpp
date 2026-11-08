#include "App.hpp"
#include "CustomError.hpp"

int ConvertInputToInt(const std::string &Input, const int &MaxRange) { // MaxRange include the exit / return case
    int IntChoice = 0;
    try {
        size_t Pos = 0;
        IntChoice = std::stoi(Input, &Pos);

        // Verify if all the string is integer
        if (Pos != Input.size()) {
            throw UnknownTypeError("Le choix doit etre un entier.");
        }

        // Verify all if the string is integer
        if (IntChoice < 1 || IntChoice > MaxRange) {
            std::string MaxRangeStr = std::to_string(MaxRange); 
            throw InvalideArg("Le choix doit etre compris entre 1 et " + MaxRangeStr);
        }

    } catch (const std::invalid_argument&) { // stoi error : if no integer in string
        std::cerr << "Erreur : le choix doit etre un entier.\n";
        IntChoice = 0;
    } catch (const std::out_of_range&) { // stoi error : if int but more than 32bits 
        std::cerr << "Erreur : nombre trop grand.\n";
        IntChoice = 0;
    } catch (const UnknownTypeError& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        IntChoice = 0;
    } catch (const InvalideArg& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        IntChoice = 0;
    }
    return IntChoice;
}

void App::run() {
    this->showMenu();
}

void App::showMenu() {
    /*
+-------------+  +---+    +---+   +----------+
|             |  |   |    |   |   |          |
+----+   +----+  |   |    |   |   |  --------+
     |   |       |   |    |   |   |  |
     |   |       |   [====]   |   |  [===]  
     |   |       |   |    |   |   |  |
     |   |       |   |    |   |   |  --------+
     |   |       |   |    |   |   |          |
     +---+       +---+    +---+   +----------+

+---+           +---+   +--------+    +----+     +--+   +--+    +--+  +--------+
 \  \           /  /    |        |    |     \    |  |   |  |    |  |  |        |
  |  |         |  |     |  ------+    |  |\  |   |  |   |  |    |  |  |  ------+
   \  \       /  /      |  |          |  | |  \  |  |   |  |    |  |  |  |
    |  |     |  |       |  [===]      |  |  \  \ |  |   |  |    |  |  |  [===]  
     \  \   /  /        |  |          |  |   |  ||  |   |  |    |  |  |  |
      |  +-+  |         |  ------+    |  |    \  |  |   |  +----+  |  |  ------+
       \     /          |        |    |  |     \    |   |          |  |        |
        +---+           +--------+    +--+      +---+   +----------+  +--------+

+-------------------------------------------------------------------------------------+
    */ 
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
    std::cout << "\t\033[33mBienvenue sur THEVENUS.\033[0m \n";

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
            break;
        default:
            break;
    }
}

void App::showProgramme() {
    std::cout << "Programme - " << "X" << " événement du " << "A" << " au " << "B" << "\n";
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
