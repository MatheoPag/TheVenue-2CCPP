#include <filesystem>
#include <sstream>
#include <memory>
#include <vector>
#include <map>
#include <tuple>
#include <string>
#include "Room.hpp"
#include "Event.hpp"
#include "Booking.hpp"
#include "Data.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include "App.hpp"

std::tuple<std::string, std::string, std::unique_ptr<Event>> MakeEvent(std::istream& ss) {
    std::string Type;
    std::getline(ss, Type, ';');

    std::unique_ptr<Event> Prototype;
    for (auto& Candidate : GetEventTypes()) {
        if (Candidate->GetType() == Type) {
            Prototype = std::move(Candidate);
            break;
        }
    }
    if (!Prototype) {
        throw UnknownTypeError{"unknown item type: " + Type};
    }

    std::string RoomName;
    std::getline(ss, RoomName, ';');
    CheckTextField(RoomName, "RoomName");

    std::unique_ptr<Event> Created = Prototype->Clone();
    for (const std::string& Name : Prototype->GetParameters()) {
        std::string Raw;
        if (!std::getline(ss, Raw, ';')) {
            throw InvalideArg{"missing value for [" + Name + "]"};
        }
        if (!Raw.empty() && Raw.back() == '\r') {
            Raw.pop_back();
        }
        if (!Created->SetSavedValue(Name, Raw)) {
            throw InvalideArg{"unknown parameter [" + Name + "]"};
        }
    }
    Created->Validate();
    return {Created->GetName(), RoomName, std::move(Created)};
}

Data::Data(const std::string& Filepath) : m_Filepath{Filepath} {
    
}

bool Data::SaveExist() {
    return std::filesystem::exists(m_Filepath);
}

void Data::InitSave(App& TargetApp){
    std::ofstream output_file;
    try {
        output_file.open(m_Filepath);
        if (!output_file.is_open()) {
            throw FileCreationTypeError{"Error in creating file!"};
        }
        std::cout << "Avant de commencer, vous aurez besoin d'au moins une salle.\n";
        
        std::pair<std::string, std::size_t> NewRoomInfos{"", 0};
        while (NewRoomInfos == std::make_pair(std::string(""), std::size_t(0))) {
            NewRoomInfos = RoomForm(false);
        }
        TargetApp.AddRoom(std::make_unique<Room>(NewRoomInfos.first, NewRoomInfos.second));

        this->Save(TargetApp);
    } catch (std::exception &e) {
        std::cerr << e.what() << "\n";
    }
}

bool Data::Load(App& TargetApp) {
    if (!SaveExist()) {
        this->InitSave(TargetApp);
        return true;
    }

    std::cout << "Lecture du fichier " << m_Filepath << "...\n";
    std::ifstream f(m_Filepath);

    std::string line;

    std::vector<std::tuple<std::size_t, std::string, std::unique_ptr<Booking>>> tmp_bookings;
    std::map<std::string, std::unique_ptr<Room>> tmp_rooms;
    std::map<std::string, std::tuple<std::size_t, std::string, std::unique_ptr<Event>>> tmp_events;
    size_t LineNumber = 0;
    size_t ErrorCount = 0;
    while (std::getline(f, line)) {
        LineNumber++;
        if (!line.size() || line[0] == '#') {
            continue;
        }
        try {
            std::stringstream ss{line};
            std::string tag;
            std::getline(ss, tag, ';');
            if (tag == "ROOM") {
                std::string Name; std::getline(ss, Name, ';');
                CheckTextField(Name, "RoomName");
                if (tmp_rooms.find(Name) != tmp_rooms.end()) {
                    throw InvalideArg{"room name already used [" + Name + "]"};
                }
                std::string Capacity; std::getline(ss, Capacity, ';');
                tmp_rooms[Name] = std::make_unique<Room>(Name, ConvertToSizeT(Capacity, "Capacity"));
            } else if (tag == "EVENT") {
                auto [EventName, RoomName, EventObj] = MakeEvent(ss);
                // Bookings find their event by name, so two events cannot share a name
                if (tmp_events.find(EventName) != tmp_events.end()) {
                    throw InvalideArg{"event name already used [" + EventName + "]"};
                }
                tmp_events[EventName] = std::make_tuple(LineNumber, RoomName, std::move(EventObj));
            } else if (tag == "BOOKING") {
                std::string FirstName; std::getline(ss, FirstName, ';');
                std::string LastName; std::getline(ss, LastName, ';');
                std::string EventName; std::getline(ss, EventName, ';');
                CheckTextField(FirstName, "FirstName");
                CheckTextField(LastName, "LastName");
                CheckTextField(EventName, "EventName");
                tmp_bookings.push_back(std::make_tuple(LineNumber, EventName, std::make_unique<Booking>(FirstName, LastName)));
            } else {
                throw UnknownTypeError{"unknown item type: " + tag};
            }
        } catch (std::exception &e) {
            std::cerr << "[Error] " << m_Filepath << " line " << LineNumber << " : " << e.what() << "\n";
            ErrorCount++;
        }
    }

    // At this point all data have been collected.
    for (size_t i=0; i < tmp_bookings.size(); i++) {
        std::size_t tmp_line = std::get<0>(tmp_bookings[i]);
        std::string tmp_event_name = std::get<1>(tmp_bookings[i]);
        std::unique_ptr<Booking> tmp_booking = std::move(std::get<2>(tmp_bookings[i]));

        auto EventIt = tmp_events.find(tmp_event_name);
        if (EventIt == tmp_events.end()) {
            std::cerr << "[Error] " << m_Filepath << " line " << tmp_line << " : unknown event: " << tmp_event_name << "\n";
            ErrorCount++;
            continue;
        }
        try {
            std::get<2>(EventIt->second)->RegisterBooking(std::move(tmp_booking));
        } catch (const BookingError& Error) {
            std::cerr << "[Error] " << m_Filepath << " line " << tmp_line << " : " << Error.what() << "\n";
            ErrorCount++;
        }
    }

    for (auto& [Key, Value] : tmp_events) {
        auto& [EventLine, RoomName, EventObj] = Value;
        auto RoomFind = tmp_rooms.find(RoomName);
        if (RoomFind == tmp_rooms.end()) {
            std::cerr << "[Error] " << m_Filepath << " line " << EventLine << " : unknown room: " << RoomName << "\n";
            ErrorCount++;
            continue;
        }
        try {
            RoomFind->second->RegisterEvent(std::move(EventObj));
        } catch (const InvalideArg& Error) {
            std::cerr << "[Error] " << m_Filepath << " line " << EventLine << " : " << Error.what() << "\n";
            ErrorCount++;
        }
    }

    // A wrong file must never give a half-loaded programme
    if (ErrorCount > 0) {
        std::cerr << "[Error] " << ErrorCount << " error(s) in " << m_Filepath << ", nothing loaded.\n";
        return false;
    }

    for (auto& [Key, Value] : tmp_rooms) {
        TargetApp.AddRoom(std::move(Value));
    }
    return true;
}

bool Data::Save(const App& TargetApp){
    std::ofstream OutputFile;
    try {
        OutputFile.open(m_Filepath);
        if (!OutputFile.is_open()) {
            throw FileCreationTypeError{"cannot open file: " + m_Filepath};
        }

        OutputFile << "# ROOM;Name;Capacity\n";
        for (const auto& EventType : GetEventTypes()) {
            OutputFile << "# EVENT;" << EventType->GetType() << ";Room";
            for (const std::string& Name : EventType->GetParameters()) {
                OutputFile << ";" << Name;
            }
            OutputFile << "\n";
        }
        OutputFile << "# BOOKING;FirstName;LastName;EventName\n\n";

        for (const std::unique_ptr<Room>& Rooms : TargetApp.GetRooms()) {
            if (!Rooms) {
                std::cerr << "[Error] empty room skipped.\n";
                continue;
            }
            OutputFile << Rooms->GetRawInfos();
        }

        OutputFile.close();
        if (OutputFile.fail()) {
            throw FileWriteError{"cannot write file: " + m_Filepath};
        }
    } catch (std::exception &e) {
        std::cerr << "[Error] " << e.what() << "\n";
        return false;
    }
    return true;
};
