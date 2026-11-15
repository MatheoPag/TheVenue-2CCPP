#include "Screening.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"

Screening::Screening(const std::string& Name, const std::string& EventDate, std::size_t Duration,
                    double Price, std::size_t StartTime, std::size_t NbSeats,
                    std::size_t AgeRating)
    : Event{Name, EventDate, Duration, Price, StartTime, NbSeats},
        m_AgeRating{AgeRating} {
    CheckScreeningRules();
}

void Screening::CheckScreeningRules() const {
    // The highest rating is "forbidden under 18"
    if (m_AgeRating > 18) {
        throw InvalideArg{"AgeRating must be 18 or lower [" + std::to_string(m_AgeRating) + "]"};
    }
}

void Screening::validate() const {
    Event::validate();
    CheckScreeningRules();
}

std::unique_ptr<Event> Screening::clone() const { return std::make_unique<Screening>(*this); }

std::vector<std::string> Screening::getParameters() const {
    std::vector<std::string> Parameters = Event::getParameters();
    Parameters.push_back("AgeRating");
    return Parameters;
}

std::string Screening::getParameter(const std::string& name) const {
    if (name == "AgeRating") { return std::to_string(m_AgeRating); }
    return Event::getParameter(name);
}

bool Screening::setParameter(const std::string& name, const std::string& value) {
    if (name == "AgeRating") {
        m_AgeRating = ConvertToSizeT(value, name);
    } else {
        return Event::setParameter(name, value);
    }
    return true;
}

void Screening::display() const {}

std::string Screening::GetType() const { return "SCREENING"; }

std::string Screening::GetExtraRawInfos() const {
    return ";" + std::to_string(m_AgeRating);
}

std::string Screening::GetDetail() const {
    return "Recomandation d'âge : " + std::to_string(m_AgeRating) + " ans";
};