#include "Screening.hpp"
#include "Utils.hpp"

Screening::Screening(const std::string& Name, const std::string& EventDate, std::size_t Duration,
                     double Price, std::size_t StartTime, std::size_t NbSeats,
                     std::size_t AgeRating)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
      m_AgeRating{AgeRating} {}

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