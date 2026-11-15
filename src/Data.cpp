#include <filesystem>
#include <sstream>
#include <memory>
#include <vector>
#include <map>
#include <tuple>
#include <string>
#include "Room.hpp"
#include "Event.hpp"
#include "Play.hpp"
#include "Concert.hpp"
#include "Screening.hpp"
#include "Booking.hpp"
#include "Data.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"
#include "App.hpp"

std::tuple<std::string, std::string, std::unique_ptr<Event>> MakeEvent(std::istream& ss) {
    std::tuple<std::string, std::string, std::unique_ptr<Event>> tmp_event;

    std::string Type, RoomName, EventName, Date, StartTime, DurationMinutes, SellableSeats, Price;

    std::getline(ss, Type, ';');
	std::getline(ss, RoomName, ';');
	std::getline(ss, EventName, ';');
	std::getline(ss, Date, ';');
	std::getline(ss, StartTime, ';');
	std::getline(ss, DurationMinutes, ';');
	std::getline(ss, Price, ';');
	std::getline(ss, SellableSeats, ';');

    CheckTextField(RoomName, "RoomName");
    size_t SizeTStartTime = ConvertToSizeT(StartTime, "StartTime");
    size_t SizeTDurationMinutes = ConvertToSizeT(DurationMinutes, "DurationMinutes");
    size_t SizeTSellableSeats = ConvertToSizeT(SellableSeats, "SellableSeats");
    double DoublePrice = ConvertToPrice(Price, "Price");

    if (Type == "PLAY") {
        std::string ActCount, IntervalAfterAct, IntervalDuration;
        std::getline(ss, ActCount, ';');
        std::getline(ss, IntervalAfterAct, ';');
        std::getline(ss, IntervalDuration, ';');
        size_t SizeTActCount = ConvertToSizeT(ActCount, "ActCount");
        size_t SizeTIntervalAfterAct = ConvertToSizeT(IntervalAfterAct, "IntervalAfterAct");
        size_t SizeTIntervalDuration = ConvertToSizeT(IntervalDuration, "IntervalDuration");

        tmp_event = {
            EventName, RoomName, std::make_unique<Play>(
                EventName, Date, SizeTDurationMinutes, DoublePrice,
                SizeTStartTime, SizeTSellableSeats, 
                SizeTIntervalAfterAct, SizeTIntervalDuration, SizeTActCount
            )
        };
        return tmp_event;

    } else if (Type == "CONCERT") {
        std::string MusicGenre, SoundCheckStart, SoundCheckDuration;
        std::getline(ss, MusicGenre, ';');
        std::getline(ss, SoundCheckStart, ';');
        std::getline(ss, SoundCheckDuration, ';');
        size_t SizeTSoundCheckStart = ConvertToSizeT(SoundCheckStart, "SoundCheckStart");
        size_t SizeTSoundCheckDuration = ConvertToSizeT(SoundCheckDuration, "SoundCheckDuration");

        tmp_event = {
            EventName, RoomName, std::make_unique<Concert>(
                EventName, Date, SizeTDurationMinutes, DoublePrice,
                SizeTStartTime, SizeTSellableSeats, 
                MusicGenre, SizeTSoundCheckStart, SizeTSoundCheckDuration
            )
        };
        return tmp_event;

    } else if (Type == "SCREENING") {
        std::string AgeRating; std::getline(ss, AgeRating, ';');
        size_t SizeTAgeRating = ConvertToSizeT(AgeRating, "AgeRating");

        tmp_event = {
            EventName, RoomName, std::make_unique<Screening>(
                EventName, Date, SizeTDurationMinutes, DoublePrice,
                SizeTStartTime, SizeTSellableSeats, 
                SizeTAgeRating)
            };
        return tmp_event;
    }  
    throw UnknownTypeError{"unknown item type: " + Type};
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

    std::vector<std::pair<std::string, std::unique_ptr<Booking>>> tmp_bookings;
    std::map<std::string, std::unique_ptr<Room>> tmp_rooms;
    std::map<std::string, std::pair<std::string, std::unique_ptr<Event>>> tmp_events;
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
                tmp_events[EventName] = std::make_pair(RoomName, std::move(EventObj));
            } else if (tag == "BOOKING") {
                std::string FirstName; std::getline(ss, FirstName, ';');
                std::string LastName; std::getline(ss, LastName, ';');
                std::string EventName; std::getline(ss, EventName, ';');
                CheckTextField(FirstName, "FirstName");
                CheckTextField(LastName, "LastName");
                CheckTextField(EventName, "EventName");
                tmp_bookings.push_back(std::make_pair(EventName, std::make_unique<Booking>(FirstName, LastName)));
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
        std::unique_ptr<Booking> tmp_booking = std::move(tmp_bookings[i].second);
        std::string tmp_event_name = tmp_bookings[i].first;
        
        auto EventIt = tmp_events.find(tmp_event_name);
        if (EventIt == tmp_events.end()) {
            std::cerr << "[Error] unknown event: " << tmp_event_name << "\n";
            ErrorCount++;
            continue;
        }
        try {
            EventIt->second.second->RegisterBooking(std::move(tmp_booking));
        } catch (const BookingError& Error) {
            std::cerr << "[Error] " << Error.what() << "\n";
            ErrorCount++;
        }
    }

    for (auto& [Key, Value] : tmp_events) {
        auto RoomFind = tmp_rooms.find(Value.first);
        if (RoomFind == tmp_rooms.end()) {
            std::cerr << "[Error] unknown room: " << Value.first << "\n";
            ErrorCount++;
            continue;
        }
        try {
            RoomFind->second->RegisterEvent(std::move(Value.second));
        } catch (const InvalideArg& Error) {
            std::cerr << "[Error] " << Error.what() << "\n";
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

        OutputFile << "# ROOM;Name;Capacity\n"
                    << "# EVENT;PLAY;Room;Name;Date;StartTime;Duration;Price;SellableSeats;ActCount;IntervalAfterAct;IntervalDuration\n"
                    << "# EVENT;CONCERT;Room;Name;Date;StartTime;Duration;Price;SellableSeats;MusicGenre;SoundCheckStart;SoundCheckDuration\n"
                    << "# EVENT;SCREENING;Room;Name;Date;StartTime;Duration;Price;SellableSeats;AgeRating\n"
                    << "# BOOKING;FirstName;LastName;EventName\n\n";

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
