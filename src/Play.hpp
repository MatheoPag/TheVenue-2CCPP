#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Play : public Event
{
private:
    std::size_t m_IntervalAfterAct;
    std::size_t m_IntervalDuration;
    std::size_t m_ActCount;

    void CheckPlayRules() const;

public:
    Play(const std::string& Name, const std::string& EventDate, std::size_t Duration,
        double Price, std::size_t StartTime, std::size_t NbSeats,
        std::size_t IntervalAfterAct, std::size_t IntervalDuration, std::size_t ActCount);

    void validate() const override;
    std::unique_ptr<Event> clone() const override;
    std::vector<std::string> getParameters() const override;
    std::string getParameter(const std::string& name) const override;
    bool setParameter(const std::string& name, const std::string& value) override;
    void display() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    void playDisplay() const;
    std::string GetDetail() const override;
};
