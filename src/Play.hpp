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
    Play();
    Play(const std::string& Name, const std::string& EventDate, std::size_t Duration,
        double Price, std::size_t StartTime, std::size_t NbSeats,
        std::size_t IntervalAfterAct, std::size_t IntervalDuration, std::size_t ActCount);

    void Validate() const override;
    std::unique_ptr<Event> Clone() const override;
    std::vector<std::string> GetParameters() const override;
    std::string GetParameter(const std::string& Name) const override;
    bool SetParameter(const std::string& Name, const std::string& Value) override;
    bool IsSavedAsMinutes(const std::string& Name) const override;
    void Display() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    void PlayDisplay() const;
    std::string GetDetail() const override;
};
