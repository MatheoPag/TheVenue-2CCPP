#include <filesystem>
#include <sstream>
#include <memory>
#include <vector>
#include "Room.hpp"
#include "Event.hpp"
#include "Play.hpp"
#include "Concert.hpp"
#include "Screening.hpp"
#include "Booking.hpp"
#include "Data.hpp"
#include "CustomError.hpp"

std::unique_ptr<Event> MakeEvent(std::istream& ss) {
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
        
        return std::make_unique<Play>(
            EventName, Date, SizeTDurationMinutes, FloatPrice,
            SizeTStartTime, SizeTSellableSeats, 
            SizeTIntervalAfterAct, SizeTIntervalDuration, SizeTActCount
        );

    } else if (Type == "CONCERT") {
        std::string MusicGenre, SoundCheckStart, SoundCheckDuration;
        std::getline(ss, MusicGenre, ';');
        std::getline(ss, SoundCheckStart, ';');
        std::getline(ss, SoundCheckDuration, ';');
        size_t SizeTSoundCheckStart = static_cast<size_t>(std::stoull(SoundCheckStart));
        size_t SizeTSoundCheckDuration = static_cast<size_t>(std::stoull(SoundCheckDuration));

        return std::make_unique<Concert>(
            EventName, Date, SizeTDurationMinutes, FloatPrice,
            SizeTStartTime, SizeTSellableSeats, 
            MusicGenre, SizeTSoundCheckStart, SizeTSoundCheckDuration
        );

    } else if (Type == "SCREENING") {
        std::string AgeRating; std::getline(ss, AgeRating, ';');
        size_t SizeTAgeRating = static_cast<size_t>(std::stoull(AgeRating));

        return std::make_unique<Screening>(
            EventName, Date, SizeTDurationMinutes, FloatPrice,
            SizeTStartTime, SizeTSellableSeats, 
            SizeTAgeRating
        );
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

    std::vector<std::unique_ptr<Room>> tmp_rooms;
    std::vector<std::unique_ptr<Event>> tmp_event;
    std::vector<std::unique_ptr<Booking>> tmp_bookings;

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
                tmp_rooms.push_back( std::make_unique<Room>(name, capacity));
            } else if (tag == "EVENT") {
                tmp_event.push_back(MakeEvent(ss));
            } else if (tag == "BOOKING") {
                std::string firstname; std::getline(ss, firstname, ';');
                std::string lastname; std::getline(ss, lastname, ';');
                tmp_bookings.push_back( std::make_unique<Booking>(firstname, lastname));
            } else {
                throw UnknownTypeError{"unknown item type: " + tag};
            }
        } catch (std::exception &e) {
            std::cerr << "Error : " << e.what() << "\n";
        }
    }
}
