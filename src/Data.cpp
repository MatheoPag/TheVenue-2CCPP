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

    size_t SizeTStartTime = static_cast<size_t>(std::stoull(StartTime));
    size_t SizeTDurationMinutes = static_cast<size_t>(std::stoull(DurationMinutes));
    size_t SizeTSellableSeats = static_cast<size_t>(std::stoull(SellableSeats));
    float FloatPrice = std::stof(Price);

    if (Type == "PLAY") {
        std::string ActCount, IntervalAfterAct, IntervalDuration;
        std::getline(ss, ActCount, ';');
        std::getline(ss, IntervalAfterAct, ';');
        std::getline(ss, IntervalDuration, ';');
        size_t SizeTActCount = static_cast<size_t>(std::stoull(ActCount));
        size_t SizeTIntervalAfterAct = static_cast<size_t>(std::stoull(IntervalAfterAct));
        size_t SizeTIntervalDuration = static_cast<size_t>(std::stoull(IntervalDuration));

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
        size_t SizeTSoundCheckStart = static_cast<size_t>(std::stoull(SoundCheckStart));
        size_t SizeTSoundCheckDuration = static_cast<size_t>(std::stoull(SoundCheckDuration));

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
        size_t SizeTAgeRating = static_cast<size_t>(std::stoull(AgeRating));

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

bool Data::file_existe() {
    return std::filesystem::exists(m_Filepath);
}

void Data::load(App& app) {
    std::cout << "Lecture du fichier " << m_Filepath << "...\n";
    std::ifstream f(m_Filepath);

    std::string line;

    std::map<std::string, std::unique_ptr<Booking>> tmp_bookings;
    std::map<std::string, std::unique_ptr<Room>> tmp_rooms;
    std::map<std::string, std::pair<std::string, std::unique_ptr<Event>>> tmp_events;

    while (std::getline(f, line)) {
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
                tmp_bookings[EventName] = std::make_unique<Booking>(FirstName, LastName);
            } else {
                throw UnknownTypeError{"unknown item type: " + tag};
            }
        } catch (std::exception &e) {
            std::cerr << "[Error] " << e.what() << "\n";
        }
    }

    std::cout << "[Info] All data have been collected.\n";
    std::cout << "[Info] Initialising Bookings.\n";
    for (auto& [Key, Value] : tmp_bookings) {
        auto EventIt = tmp_events.find(Key);
        if (EventIt == tmp_events.end()) {
            std::cerr << "[Error] unknown event: " << Key << "\n";
            continue;
        }
        std::cout << "On trainte la reservation de [" << Value->GetName() << "] pour [" << Key << "].\n";
        EventIt->second.second->RegisterBooking(std::move(Value));
    }

    std::cout << "[Info] Initialising Events.\n";
    for (auto& [Key, Value] : tmp_events) {
        auto RoomFind = tmp_rooms.find(Value.first);
        if (RoomFind == tmp_rooms.end()) {
            std::cerr << "[Error] unknown room: " << Value.first << "\n";
            continue;
        }
        std::cout << "On creer un event [" << Key << "] dans [" << Value.first << "]\n";
        RoomFind->second->RegisterEvent(std::move(Value.second));
    }
    
    std::cout << "[Info] Initialising Rooms.\n";
    for (auto& [Key, Value] : tmp_rooms) {
        app.AddRoom(std::move(Value));
    }
    
}
