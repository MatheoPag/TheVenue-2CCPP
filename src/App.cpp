#include "App.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include <algorithm>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>

void App::logoAffichage(){
        std::cout << "+-------------------------------------------------------------------------------+""\n";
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
    std::cout << "+--+       +--+   +--------+    +----+     +--+   +--+    +--+  +--------+""\n";
    std::cout << "|  |       |  |   |        |    |     \\    |  |   |  |    |  |  |        |""\n";
    std::cout << " \\  \\      /  /   |  ------+    |  |\\  |   |  |   |  |    |  |  |  ------+""\n";
    std::cout << "  |  |    |  |    |  |          |  | |  \\  |  |   |  |    |  |  |  |""\n";
    std::cout << "  |  |    |  |    |  [===]      |  |  \\  \\ |  |   |  |    |  |  |  [===]  ""\n";
    std::cout << "  \\  \\   /  /     |  |          |  |   |  ||  |   |  |    |  |  |  |""\n";
    std::cout << "   |  +-+  |      |  ------+    |  |    \\  |  |   |  +----+  |  |  ------+""\n";
    std::cout << "    \\     /       |        |    |  |     \\    |   |          |  |        |""\n";
    std::cout << "     +---+        +--------+    +--+      +---+   +----------+  +--------+""\n";
        std::cout << "\n";
        std::cout << "+-------------------------------------------------------------------------------+""\n";

        std::cout << "\n";
    std::cout << "\t\t\t\t\033[33mBienvenue sur THE VENUS.\033[0m \n";
}

void App::run() {
    this->Describe();
    ClearScreen();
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
            ClearScreen();
            this->showProgramme(true);
            break;
        case 2 :
            ClearScreen();
            this->bookSeats();
            break;
        case 3 :
            ClearScreen();
            this->adminMenu();
            break;
        case 4 :
            std::cout << "Au revoir !\n";
            m_Running = false;
            break;
        default:
            break;
    }
}

std::vector<std::pair<Room*,Event*>> App::GetAndSortEvent(bool Filtred){
    std::vector<std::pair<Room*,Event*>> Entries;

    // récupération des event
    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Entries.push_back(std::make_pair(RoomPtr.get(),EventPtr.get()));
        }
    }

    // tri
    std::sort(Entries.begin(), Entries.end(), [](const std::pair<Room*, Event*>& A, 
                                                const std::pair<Room*, Event*>& B) {
        if (A.second->GetDate() != B.second->GetDate()) {
            return A.second->GetDate() < B.second->GetDate();
        }
        return A.second->GetStartTime() < B.second->GetStartTime();
    });
    // [TODO] si parametre activer, garder que les non pleins.
    if (Filtred) {
        Entries.erase(
            std::remove_if(Entries.begin(), Entries.end(),
                [](const std::pair<Room*, Event*>& A) {
                    return A.second->GetBookingCount() >= A.second->GetNbSeats();
                }),
            Entries.end());
    }
    return Entries;
};



std::vector<std::pair<Room*,Event*>> App::showProgramme(bool detailed) {
    std::vector<std::pair<Room*,Event*>> Entries = this->GetAndSortEvent(!detailed);

    // [TODO] -> si parametre activer, afficher detailler ou non. (pour reservation ou non.) moitier CHECK 
        // si non détailler -> Index en first de la ligne

    // Afficahge (manque les couleurs)
    std::cout << "\033[33mProgramme\033[0m\n\n";
    for (size_t i=0; i < Entries.size(); i++) {
        const std::pair<Room*,Event*> E = Entries[i];
        // [TODO] -> Selon type, afficher une ligne differente -> CHECK
            if (detailed == false){
                std::cout << "\033[33m" << i+1 << ". \033[0m \033[36m" << E.second->GetDate() << "\033[0m " << MinutesToHour(E.second->GetStartTime()) 
                        << " | Places : " << E.second->GetBookingCount() 
                        << " / " << E.second->GetNbSeats() << "\n";
                std::cout << "  " << E.second->GetName() << " | Duree : " << MinutesToHour(E.second->GetDuration()) << "\n";
                std::cout << "\033[32m  Prix : " << E.second->GetPrice() << " EUR \033[0m\n\n";;
            }
        else {
            std::cout <<"\033[36m" << E.second->GetDate() << "\033[0m  " << MinutesToHour(E.second->GetStartTime())
                    << "     " << E.first->GetName() << "\n";
            std::cout << "  [" << E.second->GetType() << "] " << E.second->GetName() << "\n";
            std::cout << "  " <<E.second->GetDetail() << "\n";
            std::cout << "  Duree : " << MinutesToHour(E.second->GetDuration()) << "\n";
            std::cout << "\033[32m  Prix : " << E.second->GetPrice() << " EUR \033[0m \n";
            std::cout << "  Places : " << E.second->GetBookingCount()
                    << " / " << E.second->GetNbSeats() << "\n\n";
        }
    }

    if (Entries.size() == 0){
        std::cout << "Aucun événement prévu pour le moment...\n\n";
    } 
    return Entries;
}

void App::bookSeats() {
    std::vector<std::pair<Room*,Event*>> programmeList = this->showProgramme(false);
    if (programmeList.size() > 0) {
        std::string Choice = "0";
        while (Choice != "y" && Choice != "n" ) {
            std::cout << "Voulez vous réserver ? (y ou n) : ";
            std::cin >> Choice;
            if (Choice == "n"){
                ClearScreen();
                return;
            }
            if (Choice == "y"){
                int EventIndex;
                std::string FirstName,LastName; 
                std::tie(EventIndex, FirstName, LastName) = BookingForm(programmeList);
                try {
                    programmeList[EventIndex-1].second->RegisterBooking(std::make_unique<Booking>(Booking(FirstName, LastName)));
                    ClearScreen();
                    std::cout << "\n""Réserver avec succès :) \n\n";
                } catch (const BookingError& Error) {
                    std::cerr << "[Error] " << Error.what() << "\n";
                }
                return;
            } 
            else {
                std::cerr << "[Error] The name must contain 'y or n'.\n";
            }
        };
    }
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
