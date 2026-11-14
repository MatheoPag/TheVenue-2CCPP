#include "App.hpp"
#include "Data.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include "Room.hpp"
#include "Event.hpp"

#include <algorithm>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>
#include <map>

App::App(Data& DataManager) : m_Data{DataManager} {}

void App::SaveProgramme() {
    m_Data.save(*this);
}

void App::LoadData() {
    m_Data.load(*this);
}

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

void App::LoginAdmin() {
    std::string LoginMDP = "Soleil123"; // il est méga sécure mon mdp t'a vue 
    std::string Login ;
    std::cout << "Veuillez rentré le mots de passe : " ;
    std::cin >> Login;
    if (LoginMDP == Login){
        m_RunningAdmin = true;
        while (m_RunningAdmin) {
            this->adminMenu();
        }
    }
    else{
        std::cout << "Mot de passe invalide : \n\n\n";
        return ;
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
            LoginAdmin();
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

    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Entries.push_back(std::make_pair(RoomPtr.get(),EventPtr.get()));
        }
    }

    std::sort(Entries.begin(), Entries.end(), [](const std::pair<Room*, Event*>& A, 
                                                const std::pair<Room*, Event*>& B) {
        if (A.second->GetDate() != B.second->GetDate()) {
            return A.second->GetDate() < B.second->GetDate();
        }
        return A.second->GetStartTime() < B.second->GetStartTime();
    });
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

    // Afficahge (manque les couleurs)
    std::cout << "\033[33mProgramme\033[0m\n\n";
    for (size_t i=0; i < Entries.size(); i++) {
        const std::pair<Room*,Event*> E = Entries[i];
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

std::vector<std::unique_ptr<Room>>& App::GetAndShowRooms() {
    std::cout << "\033[33mLes Salles\033[0m\n\n";
    if (m_Rooms.empty()) {
        std::cout << "Aucun événement prévu pour le moment...\n\n";
        return m_Rooms;
    }
    for (size_t i=0; i < m_Rooms.size(); i++) {
        std::cout << std::to_string(i+1) << " : " << m_Rooms[i]->GetName() << " | " << m_Rooms[i]->GetCapacity() << " places\n";
    }
    
    return m_Rooms;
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
                    this->SaveProgramme();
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
    std::cout << "\033[33mMenu ADMIN\033[0m" << "\n\n";

    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Room\n"
    << "\t\033[36m2.\033[0m Event\n"
    << "\t\033[36m3.\033[0m Quitter le mode Administrateur\n"
    << "\n";

    std::string Choice;
    

    int IntChoice = 0;
    while (IntChoice == 0) {
        std::cout << "Votre choix : ";
        std::cin >> Choice;
        IntChoice = ConvertInputToInt(Choice, 3);
    };

    switch (IntChoice) {
        case 1:
            ClearScreen();
            this->manageRooms();
            break;
        case 2 :
            ClearScreen();
            this->manageEvents();
            break;
        case 3 :
            std::cout << "Déconnection du mode administrateur \n\n";
            m_RunningAdmin = false;
            break;
        default:
            break;
    }

}


void App::ModifRoom() {
    std::vector<std::unique_ptr<Room>>& Rooms = this->GetAndShowRooms();
    int RoomIndex = 0;
    while (RoomIndex == 0) {
        std::cout << "Quel événement voulez-vous Modifier ? [or 'q' to quit] : ";
        std::string StrRoomIndex;
        std::cin >> StrRoomIndex;
        if (StrRoomIndex == "q"){
            return;
        }
        RoomIndex = ConvertInputToInt(StrRoomIndex, Rooms.size());
    }

    Room& CurrentRoom = *Rooms[RoomIndex-1];

    std::cout << "Modifier \n";
    std::pair <std::string, std::size_t> ResultModifier;
    ResultModifier = RoomForm(true); 
    if (ResultModifier != std::make_pair(std::string(""), std::size_t(0))) {
        if (ResultModifier.first != std::string("")){ CurrentRoom.SetName(ResultModifier.first); }
        if (ResultModifier.second != std::size_t(0)){ CurrentRoom.SetCapacity(ResultModifier.second); }
        this->SaveProgramme();
    } else {
        std::cout << "Modification annulé \n";
    }
}

void App::creationRoom() { 
    std::cout << "Crée \n";
    std::pair <std::string, std::size_t> ResultCreation;
    ResultCreation = RoomForm(false);
    if (ResultCreation == std::make_pair(std::string(""), std::size_t(0))) {
        std::cout << "Création annulée \n";
        return;
    }
    std::unique_ptr<Room> NewRoom = std::make_unique<Room>(ResultCreation.first, ResultCreation.second);
    std::cout << "La salle " << NewRoom->GetName() << " a " << NewRoom->GetCapacity() << "\n" ;
    this->AddRoom(std::move(NewRoom));
    this->SaveProgramme();
}

void App::manageRooms() { 
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Modifier une Room\n"
    << "\t\033[36m2.\033[0m Crée une Room\n"
    << "\t\033[36m3.\033[0m Quitter \n";

    std::string Choice;
    int IntChoice = 0;
    while (IntChoice == 0) {
        std::cout << "Votre choix : ";
        std::cin >> Choice;
        IntChoice = ConvertInputToInt(Choice, 3);
    };

    switch (IntChoice) {
        case 1:
            ClearScreen();
            this->ModifRoom();
            break;
        case 2 :
            ClearScreen();
            this-> creationRoom();
            break;
        case 3 :
            std::cout << "Déconnection du mode administrateur \n\n";
            m_RunningAdmin = false;
            break;
        default:
            break;
    }
}

void App::ModifiEvent(){
    std::vector<std::pair<Room*,Event*>> Entries = this->GetAndSortEvent(false);
    if (Entries.empty()) {
        std::cout << "Aucun événement à modifier.\n\n";
        return;
    }
    for (size_t i = 0; i < Entries.size(); i++) {
        std::cout << "\033[33m" << i+1 << ".\033[0m [" << Entries[i].second->GetType() << "] "
                << Entries[i].second->GetName() << " | " << Entries[i].second->GetDate() << " "
                << MinutesToHour(Entries[i].second->GetStartTime()) << " | " << Entries[i].first->GetName() << "\n";
    }

    int EventIndex = 0;
    while (EventIndex == 0) {
        std::cout << "Quel événement voulez-vous modifier ? [or 'q' to quit] : ";
        std::string StrEventIndex;
        std::cin >> StrEventIndex;
        if (StrEventIndex == "q"){
            return;
        }
        EventIndex = ConvertInputToInt(StrEventIndex, Entries.size());
    }

    Room& CurrentRoom = *Entries[EventIndex-1].first;
    const Event& CurrentEvent = *Entries[EventIndex-1].second;

    std::map<std::string, std::string> NewValues = EventForm(CurrentEvent);
    if (NewValues.empty()) {
        std::cout << "Aucune modification effectuée.\n";
        return;
    }

    try {
        std::unique_ptr<Event> Candidate = CurrentEvent.clone();
        for (const auto& [Name, Value] : NewValues) {
            if (!Candidate->setParameter(Name, Value)) {
                throw InvalideArg{"unknown parameter [" + Name + "]"};
            }
        }
        validateEvent(CurrentRoom, *Candidate, &CurrentEvent);

        std::cout << "\nModifications :\n";
        for (const auto& [Name, Value] : NewValues) {
            std::cout << "  " << Name << " : " << CurrentEvent.getParameter(Name) << " -> " << Value << "\n";
        }
        std::string Confirm;
        while (Confirm != "y" && Confirm != "n") {
            std::cout << "\nConfirmer la modification ? [y or n] : ";
            std::cin >> Confirm;
        }
        if (Confirm == "n") {
            std::cout << "Modification annulée.\n";
            return;
        }

        CurrentRoom.ReplaceEvent(&CurrentEvent, std::move(Candidate));
        std::cout << "Événement modifié.\n";
        this->SaveProgramme();
    } catch (const InvalideArg& Error) {
        std::cerr << "[Error] " << Error.what() << "\nModification annulée.\n";
    }
}

void App::creationEvent() {

}

void App::manageEvents() {
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Modifier une Room\n"
    << "\t\033[36m2.\033[0m Crée une Room\n"
    << "\t\033[36m3.\033[0m Crée une Room\n"
    << "\t\033[36m4.\033[0m Quitter \n";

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
            this-> ModifiEvent();
            break;
        case 2 :
            ClearScreen();
            this-> creationEvent();
            break;
        case 3 :
            ClearScreen();
            // this-> creationRoom(); ici un analyse
            break;
        case 4 :
            std::cout << "Déconnection du mode administrateur \n\n";
            m_RunningAdmin = false;
            break;
        default:
            break;
    }
}


void App::validateEvent(const Room& TargetRoom, const Event& Candidate, const Event* Ignored) const {
    Candidate.validate();
    // Bookings find their event by name in the save file
    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            if (EventPtr.get() != Ignored && EventPtr->GetName() == Candidate.GetName()) {
                throw InvalideArg{"event name already used [" + Candidate.GetName() + "]"};
            }
        }
    }
    TargetRoom.CheckEvent(Candidate, Ignored);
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
