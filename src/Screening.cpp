#include "Screening.hpp"
#include "CustomError.hpp"
#include "Utils.hpp"

Screening::Screening() : Event{}, m_AgeRating{0} {}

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

void Screening::Validate() const {
    Event::Validate();
    CheckScreeningRules();
}

std::unique_ptr<Event> Screening::Clone() const { return std::make_unique<Screening>(*this); }

std::vector<std::string> Screening::GetParameters() const {
    std::vector<std::string> Parameters = Event::GetParameters();
    Parameters.push_back("AgeRating");
    return Parameters;
}

std::string Screening::GetParameter(const std::string& Name) const {
    if (Name == "AgeRating") { return std::to_string(m_AgeRating); }
    return Event::GetParameter(Name);
}

bool Screening::SetParameter(const std::string& Name, const std::string& Value) {
    if (Name == "AgeRating") {
        m_AgeRating = ConvertToSizeT(Value, Name);
    } else {
        return Event::SetParameter(Name, Value);
    }
    return true;
}

void Screening::Display() const {}

std::string Screening::GetType() const { return "SCREENING"; }

std::string Screening::GetExtraRawInfos() const {
    return ";" + std::to_string(m_AgeRating);
}

std::string Screening::GetDetail() const {
    return "Recomandation d'âge : " + std::to_string(m_AgeRating) + " ans";
};