#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Screening : public Event
{
private:
    std::size_t m_AgeRating;

    void CheckScreeningRules() const;

public:
    Screening();
    Screening(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats,
            std::size_t AgeRating);

    void Validate() const override;
    std::unique_ptr<Event> Clone() const override;
    std::vector<std::string> GetParameters() const override;
    std::string GetParameter(const std::string& Name) const override;
    bool SetParameter(const std::string& Name, const std::string& Value) override;
    void Display() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    std::string GetDetail() const override;
};
