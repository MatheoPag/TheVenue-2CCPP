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
    Screening(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats,
            std::size_t AgeRating);

    void validate() const override;
    std::unique_ptr<Event> clone() const override;
    std::vector<std::string> getParameters() const override;
    std::string getParameter(const std::string& name) const override;
    bool setParameter(const std::string& name, const std::string& value) override;
    void display() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    std::string GetDetail() const override;
};
