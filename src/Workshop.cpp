#include "Workshop.hpp"
#include "Utils.hpp"
#include "CustomError.hpp"

Workshop::Workshop() : Event{}, m_SetupDuration{0} {}

void Workshop::CheckWorkshopRules() const {
    CheckTextField(m_Host, "Host");
    if (m_Level != "BEGINNER" && m_Level != "INTERMEDIATE" && m_Level != "ADVANCED") {
        throw InvalideArg{"Level must be BEGINNER, INTERMEDIATE or ADVANCED [" + m_Level + "]"};
    }
    if (m_SetupDuration == 0) {
        throw InvalideArg{"SetupDuration must be greater than 0"};
    }
    // The setup happens the same day, before the workshop starts
    if (m_SetupDuration > GetStartTime()) {
        throw InvalideArg{"the setup must start after midnight [SetupDuration "
                            + std::to_string(m_SetupDuration) + " > StartTime " + std::to_string(GetStartTime()) + "]"};
    }
}

void Workshop::Validate() const {
    Event::Validate();
    CheckWorkshopRules();
}

std::unique_ptr<Event> Workshop::Clone() const { return std::make_unique<Workshop>(*this); }

std::vector<std::string> Workshop::GetParameters() const {
    std::vector<std::string> Parameters = Event::GetParameters();
    Parameters.insert(Parameters.end(), {"Host", "Level", "SetupDuration"});
    return Parameters;
}

std::string Workshop::GetParameter(const std::string& Name) const {
    if (Name == "Host") { return m_Host; }
    if (Name == "Level") { return m_Level; }
    if (Name == "SetupDuration") { return MinutesToHour(m_SetupDuration); }
    return Event::GetParameter(Name);
}

bool Workshop::SetParameter(const std::string& Name, const std::string& Value) {
    if (Name == "Host") {
        CheckTextField(Value, Name);
        m_Host = Value;
    } else if (Name == "Level") {
        CheckTextField(Value, Name);
        m_Level = Value;
    } else if (Name == "SetupDuration") {
        m_SetupDuration = HourToMinutes(Value, Name);
    } else {
        return Event::SetParameter(Name, Value);
    }
    return true;
}

bool Workshop::IsSavedAsMinutes(const std::string& Name) const {
    return Name == "SetupDuration" || Event::IsSavedAsMinutes(Name);
}

// The room is busy from the start of the setup, not only during the workshop
std::size_t Workshop::GetOccupiedStart() const { return GetStartTime() - m_SetupDuration; }

std::string Workshop::GetType() const { return "WORKSHOP"; }

std::string Workshop::GetExtraRawInfos() const {
    return ";" + m_Host + ";" + m_Level + ";" + std::to_string(m_SetupDuration);
}

std::string Workshop::GetDetail() const {
    return "Animé par " + m_Host + " - Niveau : " + m_Level + " - Installation : " + MinutesToHour(m_SetupDuration);
}
