#include "App.hpp"
#include "Data.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include "Room.hpp"
#include "Event.hpp"
#include "Concert.hpp"
#include "Play.hpp"
#include "Screening.hpp"
#include "Workshop.hpp"

#include <algorithm>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>
#include <map>
#include <limits>

std::vector<std::unique_ptr<Event>> GetEventTypes() {
    std::vector<std::unique_ptr<Event>> Types;
    Types.push_back(std::make_unique<Concert>());
    Types.push_back(std::make_unique<Play>());
    Types.push_back(std::make_unique<Screening>());
    Types.push_back(std::make_unique<Workshop>());
    return Types;
}


App::App(Data& DataManager) : m_Data{DataManager} {}

void App::SaveProgramme() {
    m_Data.Save(*this);
}

bool App::LoadData() {
    return m_Data.Load(*this);
}

void App::LogoAffichage(){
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

void App::Run() {
    this->Describe();
    ClearScreen();
    this->LogoAffichage();
    while (m_Running) {
        this->ShowMenu();
    }
}

void App::LoginAdmin() {
    std::string LoginMDP = "CODE"; 
    std::string Login ;
    std::cout << "Veuillez rentré le mots de passe : " ;
    std::cin >> Login;
    if (LoginMDP == Login){
        m_RunningAdmin = true;
        while (m_RunningAdmin) {
            this->AdminMenu();
        }
    }
    else{
        std::cout << "Mot de passe invalide : \n\n\n";
        return ;
    }
}

void App::ShowEvent(const std::pair<Room*, Event*>& E) const {
    std::cout << "\033[36m" << E.second->GetDate() << "\033[0m  " << MinutesToHour(E.second->GetStartTime())
            << "     " << E.first->GetName() << "\n";
    std::cout << "  [" << E.second->GetType() << "] " << E.second->GetName() << "\n";
    std::cout << "  " << E.second->GetDetail() << "\n";
    std::cout << "  Duree : " << MinutesToHour(E.second->GetDuration()) << "\n";
    std::cout << "\033[32m  Prix : " << E.second->GetPrice() << " EUR \033[0m \n";
    std::cout << "  Places : " << E.second->GetBookingCount()
            << " / " << E.second->GetNbSeats() << "\n\n";
}

void App::FindEvent() {
    std::string Title;
    std::cout << "Titre exact de l'événement : ";
    std::cin >> Title;

    std::vector<std::pair<Room*, Event*>> Entries = this->GetAndSortEvent(false);

    ClearScreen();
    bool Found = false;
    for (const auto& E : Entries) {
        if (E.second->GetName() == Title) {
            if (!Found) {
                std::cout << "\033[33mRésultat\033[0m\n\n";
            }
            this->ShowEvent(E);
            Found = true;
        }
    }

    if (!Found) {
        std::cout << "Aucun événement avec le titre [" << Title << "].\n\n";
    }
}

void App::ShowMenu() {
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Afficher le programme\n"
    << "\t\033[36m2.\033[0m Réserver une place\n"
    << "\t\033[36m3.\033[0m Rechercher Par Titre\n"
    << "\t\033[36m4.\033[0m Administration\n"
    << "\t\033[36m5.\033[0m Quitter\n"
    << "\n";

    std::string Choice;
    int IntChoice = 0;
    while (IntChoice == 0) {
        std::cout << "Votre choix : ";
        std::cin >> Choice;
        IntChoice = ConvertInputToInt(Choice, 5);
    };

    switch (IntChoice) {
        case 1:
            ClearScreen();
            this->ShowProgramme(true);
            break;
        case 2 :
            ClearScreen();
            this->BookSeats();
            break;
        case 3 :
            ClearScreen();
            this->FindEvent();
            break;
        case 4 :
            ClearScreen();
            LoginAdmin();
            break;
        case 5 :
            std::cout << "Au revoir !\n";
            m_Running = false;
            break;
        default:
            break;
    }
}

std::vector<std::pair<std::string, double>> App::ComputeRoomBookings() const {
    std::vector<std::pair<std::string, double>> Result;
    for (const auto& RoomPtr : m_Rooms) {
        double Total = 0;
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Total += EventPtr->GetBookingCount();
        }
        Result.push_back({RoomPtr->GetName(), Total});
    }
    return Result;
}

std::vector<std::pair<std::string, double>> App::ComputeTypeBookings() const {
    std::map<std::string, double> PerType;
    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            PerType[EventPtr->GetType()] += EventPtr->GetBookingCount();
        }
    }
    return std::vector<std::pair<std::string, double>>(PerType.begin(), PerType.end());
}

std::vector<std::pair<std::string, double>> App::ComputeRoomRevenue() const {
    std::vector<std::pair<std::string, double>> Result;
    for (const auto& RoomPtr : m_Rooms) {
        double Total = 0;
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Total += EventPtr->GetBookingCount() * EventPtr->GetPrice();
        }
        Result.push_back({RoomPtr->GetName(), Total});
    }
    return Result;
}

double App::Total(const std::vector<std::pair<std::string, double>>& Data) {
    double Sum = 0;
    for (size_t i = 0; i < Data.size(); i++) {
        Sum += Data[i].second;
    }
    return Sum;
}

double App::Average(const std::vector<std::pair<std::string, double>>& Data) {
    return Total(Data) / Data.size();
}

std::pair<std::string, double> App::Max(const std::vector<std::pair<std::string, double>>& Data) {
    return *std::max_element(Data.begin(), Data.end(),
        [](const auto& A, const auto& B) { return A.second < B.second; });
}

std::pair<std::string, double> App::Min(const std::vector<std::pair<std::string, double>>& Data) {
    return *std::min_element(Data.begin(), Data.end(),
        [](const auto& A, const auto& B) { return A.second < B.second; });
}

std::vector<std::pair<Room*, Event*>> App::GetAndSortEvent(bool Filtred) {
    std::vector<std::pair<Room*, Event*>> Entries;

    for (const auto& RoomPtr : m_Rooms) {
        for (const auto& EventPtr : RoomPtr->GetEvents()) {
            Entries.push_back(std::make_pair(RoomPtr.get(), EventPtr.get()));
        }
    }

    if (Filtred) {
        Entries.erase(
            std::remove_if(Entries.begin(), Entries.end(),
                [](const std::pair<Room*, Event*>& A) {
                    return A.second->GetBookingCount() >= A.second->GetNbSeats();
                }),
            Entries.end());
    }

    std::stable_sort(Entries.begin(), Entries.end(),
        [](const std::pair<Room*, Event*>& A, const std::pair<Room*, Event*>& B) {
            if (A.second->GetDate() != B.second->GetDate()) {
                return A.second->GetDate() < B.second->GetDate();
            }
            return A.second->GetStartTime() < B.second->GetStartTime();
        });

    return Entries;
}


std::vector<std::pair<Room*,Event*>> App::ShowProgramme(bool Detailed ) {
    std::vector<std::pair<Room*,Event*>> Entries = this->GetAndSortEvent(!Detailed);

    std::cout << "\033[33mProgramme\033[0m\n\n";
    for (size_t i=0; i < Entries.size(); i++) {
        const std::pair<Room*,Event*> E = Entries[i];
        if (Detailed == false){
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

void App::BookSeats() {
    std::vector<std::pair<Room*,Event*>> ProgrammeList = this->ShowProgramme(false);
    if (ProgrammeList.size() > 0) {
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
                std::tie(EventIndex, FirstName, LastName) = BookingForm(ProgrammeList);
                try {
                    ProgrammeList[EventIndex-1].second->RegisterBooking(std::make_unique<Booking>(Booking(FirstName, LastName)));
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


void App::AdminMenu() {
    ClearScreen();
    std::cout << "\033[33mMenu ADMIN\033[0m" << "\n\n";

    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Room\n"
    << "\t\033[36m2.\033[0m Event\n"
    << "\t\033[36m3.\033[0m Analyse\n"
    << "\t\033[36m4.\033[0m Quitter le mode Administrateur\n"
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
            this->ManageRooms();
            break;
        case 2 :
            ClearScreen();
            this->ManageEvents();
            break;
        case 3 :
            ClearScreen();
            this->ShowAnalysis();
            break;
        case 4 :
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

void App::CreationRoom() { 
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

void App::ManageRooms() { 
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
            this-> CreationRoom();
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

    std::map<std::string, std::string> NewValues = EventForm(CurrentEvent, true);
    if (NewValues.empty()) {
        std::cout << "Aucune modification effectuée.\n";
        return;
    }

    try {
        std::unique_ptr<Event> Candidate = CurrentEvent.Clone();
        for (const auto& [Name, Value] : NewValues) {
            if (!Candidate->SetParameter(Name, Value)) {
                throw InvalideArg{"unknown parameter [" + Name + "]"};
            }
        }
        ValidateEvent(CurrentRoom, *Candidate, &CurrentEvent);

        std::cout << "\nModifications :\n";
        for (const auto& [Name, Value] : NewValues) {
            std::cout << "  " << Name << " : " << CurrentEvent.GetParameter(Name) << " -> " << Value << "\n";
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

void App::CreationEvent() {
    std::vector<std::unique_ptr<Room>>& Rooms = this->GetAndShowRooms();
    if (Rooms.empty()) {
        return;
    }
    int RoomIndex = 0;
    while (RoomIndex == 0) {
        std::cout << "Dans quelle salle voulez-vous créer l'événement ? [or 'q' to quit] : ";
        std::string StrRoomIndex;
        std::cin >> StrRoomIndex;
        if (StrRoomIndex == "q"){
            return;
        }
        RoomIndex = ConvertInputToInt(StrRoomIndex, Rooms.size());
    }
    Room& TargetRoom = *Rooms[RoomIndex-1];

    std::vector<std::unique_ptr<Event>> Types = GetEventTypes();
    std::cout << "\nQuel type d'événement ?\n";
    for (size_t i = 0; i < Types.size(); i++) {
        std::cout << "\t\033[36m" << i+1 << ".\033[0m " << Types[i]->GetType() << "\n";
    }
    int TypeIndex = 0;
    while (TypeIndex == 0) {
        std::cout << "Votre choix : ";
        std::string Choice;
        std::cin >> Choice;
        TypeIndex = ConvertInputToInt(Choice, Types.size());
    }
    std::cout << "\n";

    std::unique_ptr<Event> Candidate = std::move(Types[TypeIndex-1]);
    std::map<std::string, std::string> Values = EventForm(*Candidate, false);

    try {
        for (const auto& [Name, Value] : Values) {
            if (!Candidate->SetParameter(Name, Value)) {
                throw InvalideArg{"unknown parameter [" + Name + "]"};
            }
        }
        ValidateEvent(TargetRoom, *Candidate, nullptr);

        std::cout << "Nouvel événement [" << Candidate->GetType() << "] dans la salle " << TargetRoom.GetName() << " :\n";
        for (const std::string& Name : Candidate->GetParameters()) {
            std::cout << "  " << Name << " : " << Candidate->GetParameter(Name) << "\n";
        }
        std::string Confirm;
        while (Confirm != "y" && Confirm != "n") {
            std::cout << "\nConfirmer la création ? [y or n] : ";
            std::cin >> Confirm;
        }
        if (Confirm == "n") {
            std::cout << "Création annulée.\n";
            return;
        }

        TargetRoom.RegisterEvent(std::move(Candidate));
        std::cout << "Événement créé.\n";
        this->SaveProgramme();
    } catch (const InvalideArg& Error) {
        std::cerr << "[Error] " << Error.what() << "\nCréation annulée.\n";
    }
}

void App::ManageEvents() {
    std::cout << "Que voulez vous faire ?\n"
    << "\n"
    << "\t\033[36m1.\033[0m Modifier un événement\n"
    << "\t\033[36m2.\033[0m Crée un événement\n"
    << "\t\033[36m3.\033[0m Afficher l'analyse\n"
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
            this-> CreationEvent();
            break;
        case 3 :
            std::cout << "Déconnection du mode administrateur \n\n";
            m_RunningAdmin = false;
            break;
        default:
            break;
    }
}


void App::ValidateEvent(const Room& TargetRoom, const Event& Candidate, const Event* Ignored) const {
    Candidate.Validate();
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

void App::ShowAnalysis() {
    bool InAnalysis = true;
    while (InAnalysis) {
        std::cout << "\033[33mMenu Analyse\033[0m" << "\n\n"
        << "Que voulez vous analyser ?\n"
        << "\n"
        << "\t\033[36m1.\033[0m Salle la plus sollicitée\n"
        << "\t\033[36m2.\033[0m Type d'event le plus sollicité\n"
        << "\t\033[36m3.\033[0m Chiffre d'affaires par salle\n"
        << "\t\033[36m4.\033[0m Quitter\n"
        << "\n";

        std::string Choice;
        int IntChoice = 0;
        while (IntChoice == 0) {
            std::cout << "Votre choix : ";
            std::cin >> Choice;
            IntChoice = ConvertInputToInt(Choice, 4);
        }

        switch (IntChoice) {
            case 1:
                ClearScreen();
                this->ShowAnalysisDetail("Salles sollicitées", this->ComputeRoomBookings(), "réservations");
                break;
            case 2:
                ClearScreen();
                this->ShowAnalysisDetail("Types d'event sollicités", this->ComputeTypeBookings(), "réservations");
                break;
            case 3:
                ClearScreen();
                this->ShowAnalysisDetail("Chiffre d'affaires par salle", this->ComputeRoomRevenue(), "EUR");
                break;
            case 4:
                std::cout << "Sortie du mode Analyse \n\n";
                ClearScreen();
                InAnalysis = false;
                break;
            default:
                break;
        }
    }
}

void App::ShowAnalysisDetail(const std::string& Title, std::vector<std::pair<std::string, double>> Data, const std::string& Unit) {
    if (Data.empty()) {
        std::cout << "Aucune donnée à analyser pour le moment...\n\n";
        return;
    }

    // Classement du plus grand au plus petit (par défaut)
    std::stable_sort(Data.begin(), Data.end(),
        [](const auto& A, const auto& B) { return A.second > B.second; });

    bool InDetail = true;
    while (InDetail) {
        std::cout << "\033[33m" << Title << "\033[0m\n\n"
        << "\t\033[36m1.\033[0m Classement\n"
        << "\t\033[36m2.\033[0m Average\n"
        << "\t\033[36m3.\033[0m Maximum\n"
        << "\t\033[36m4.\033[0m Minimum\n"
        << "\t\033[36m5.\033[0m Total des recettes\n"
        << "\t\033[36m6.\033[0m Retour\n"
        << "\n";

        std::string Choice;
        int IntChoice = 0;
        while (IntChoice == 0) {
            std::cout << "Votre choix : ";
            std::cin >> Choice;
            IntChoice = ConvertInputToInt(Choice, 6);
        }

        ClearScreen();
        switch (IntChoice) {
            case 1:
                for (size_t i = 0; i < Data.size(); i++) {
                    std::cout << "\033[33m" << i + 1 << ".\033[0m " << Data[i].first
                                << " : " << Data[i].second << " " << Unit << "\n";
                }
                std::cout << "\n";
                break;
            case 2:
                std::cout << "Average : \033[32m" << Average(Data) << " " << Unit << "\033[0m\n\n";
                break;
            case 3: {
                auto Best = Max(Data);
                std::cout << "Maximum : \033[32m" << Best.first << " (" << Best.second << " " << Unit << ")\033[0m\n\n";
                break;
            }
            case 4: {
                auto Worst = Min(Data);
                std::cout << "Minimum : \033[32m" << Worst.first << " (" << Worst.second << " " << Unit << ")\033[0m\n\n";
                break;
            }
            case 5:
                std::cout << "Total : \033[32m" << Total(Data) << " " << Unit << "\033[0m\n\n";
                break;
            case 6:
                InDetail = false;
                break;
            default:
                break;
        }
    }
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
