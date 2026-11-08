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

size_t ConvertToSizeT(const std::string& Value, const std::string& FieldName) {
    // max 9 number
    if (Value.size() == 0 || Value.size() > 9) {
        throw InvalideArg{FieldName + " is not a valid number [" + Value + "]"};
    }
    // refuse "-50", "120min", "dix-neuf"
    for (std::size_t i = 0; i < Value.size(); i++) {
        if (Value[i] < '0' || Value[i] > '9') {
            throw InvalideArg{FieldName + " is not a valid number [" + Value + "]"};
        }
    }
    return static_cast<size_t>(std::stoi(Value));
}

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

    size_t SizeTStartTime = ConvertToSizeT(StartTime, "StartTime");
    size_t SizeTDurationMinutes = ConvertToSizeT(DurationMinutes, "DurationMinutes");
    size_t SizeTSellableSeats = ConvertToSizeT(SellableSeats, "SellableSeats");
    float FloatPrice = std::stof(Price);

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
                EventName, Date, SizeTDurationMinutes, FloatPrice,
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
                EventName, Date, SizeTDurationMinutes, FloatPrice,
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
                EventName, Date, SizeTDurationMinutes, FloatPrice,
                SizeTStartTime, SizeTSellableSeats, 
                SizeTAgeRating)
            };
        return tmp_event;
    }  
    throw UnknownTypeError{"unknown item type: " + Type};
}

Data::Data(std::string filepath) : m_Filepath{filepath} {
    
}

bool Data::SaveExist() {
    return std::filesystem::exists(m_Filepath);
}

void Data::InitSave(App& app){
    std::ofstream output_file;
    try {
        output_file.open(m_Filepath);
        if (!output_file.is_open()) {
            throw FileCreationTypeError{"Error in creating file!"};
        }
        std::cout << "Avant de commencer, vous aurez besoin d'au moins une salle.\n";

        std::pair NewRoomInfos = RoomForm();
        app.AddRoom(std::make_unique<Room>(NewRoomInfos.first, NewRoomInfos.second));

        this->save(app);
    } catch (std::exception &e) {
        std::cerr << e.what() << "\n";
    }
}

void Data::load(App& app) {
    if (!SaveExist()) {
        this->InitSave(app);
        return;
    }

    std::cout << "Lecture du fichier " << m_Filepath << "...\n";
    std::ifstream f(m_Filepath);

    std::string line;

    std::vector<std::pair<std::string, std::unique_ptr<Booking>>> tmp_bookings;
    std::map<std::string, std::unique_ptr<Room>> tmp_rooms;
    std::map<std::string, std::pair<std::string, std::unique_ptr<Event>>> tmp_events;
    size_t LineNumber = 0;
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
                std::string name; std::getline(ss, name, ';');
                int capacity; ss >> capacity;
                tmp_rooms[name] = std::make_unique<Room>(name, capacity);
            } else if (tag == "EVENT") {
                auto [EventName, RoomName, EventObj] = MakeEvent(ss);
                tmp_events[EventName] = std::make_pair(RoomName, std::move(EventObj));
            } else if (tag == "BOOKING") {
                std::string FirstName; std::getline(ss, FirstName, ';');
                std::string LastName; std::getline(ss, LastName, ';');
                std::string EventName; std::getline(ss, EventName, ';');
                tmp_bookings.push_back(std::make_pair(EventName, std::make_unique<Booking>(FirstName, LastName)));
            } else {
                throw UnknownTypeError{"unknown item type: " + tag};
            }
        } catch (std::exception &e) {
            std::cerr << "[Error] line " << LineNumber << " : " << e.what() << "\n";
        }
    }

    // At this point all data have been collected.
    for (size_t i=0; i < tmp_bookings.size(); i++) {
        std::unique_ptr<Booking> tmp_booking = std::move(tmp_bookings[i].second);
        std::string tmp_event_name = tmp_bookings[i].first;
        
        auto EventIt = tmp_events.find(tmp_event_name);
        if (EventIt == tmp_events.end()) {
            std::cerr << "[Error] unknown event: " << tmp_event_name << "\n";
            continue;
        }
        EventIt->second.second->RegisterBooking(std::move(tmp_booking));
    }

    std::cout << "[Info] Initialising Events.\n";
    for (auto& [Key, Value] : tmp_events) {
        auto RoomFind = tmp_rooms.find(Value.first);
        if (RoomFind == tmp_rooms.end()) {
            std::cerr << "[Error] unknown room: " << Value.first << "\n";
            continue;
        }
        RoomFind->second->RegisterEvent(std::move(Value.second));
    }
    
    for (auto& [Key, Value] : tmp_rooms) {
        app.AddRoom(std::move(Value));
    }
}

bool Data::save(const App& app){
    std::cout << "Sauvegarde dans " << m_Filepath << "...\n";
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

        for (const std::unique_ptr<Room>& Rooms : app.GetRooms()) {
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
    std::cout << "[Info] Save done.\n";
    return true;
};
