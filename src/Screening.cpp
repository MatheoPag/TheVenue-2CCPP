#include "Screening.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"

Screening::Screening(const std::string& Name, const std::string& EventDate, std::size_t Duration,
                     double Price, std::size_t StartTime, std::size_t NbSeats,
                     std::size_t AgeRating)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
      m_AgeRating{AgeRating} {
    // The highest rating is "forbidden under 18"
    if (AgeRating > 18) {
        throw InvalideArg{"AgeRating must be 18 or lower [" + std::to_string(AgeRating) + "]"};
    }
}

bool Screening::validate() const { return true; }

std::unique_ptr<Event> Screening::clone() const { return nullptr; }

std::vector<std::string> Screening::getParameters() const { return {}; }

bool Screening::setParameter(const std::string&, const std::string&) { return false; }

void Screening::display() const {}

std::string Screening::GetType() const { return "SCREENING"; }

std::string Screening::GetExtraRawInfos() const {
    return ";" + std::to_string(m_AgeRating);
}

std::string Screening::GetDetail() const {
    return "Recomandation d'âge : " + std::to_string(m_AgeRating) + " ans";
};