#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Concert : public Event
{
private:
    std::string m_MusicType;
    std::size_t m_SoundCheckTime;
    std::size_t m_SoundCheckDuration;

    void CheckConcertRules() const;

public:
    Concert();
    Concert(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats,
            const std::string& MusicType, std::size_t SoundCheckTime, std::size_t SoundCheckDuration);

    void Validate() const override;
    std::unique_ptr<Event> Clone() const override;
    std::vector<std::string> GetParameters() const override;
    std::string GetParameter(const std::string& Name) const override;
    bool SetParameter(const std::string& Name, const std::string& Value) override;
    bool IsSavedAsMinutes(const std::string& Name) const override;
    void Display() const override;
    std::size_t GetOccupiedStart() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    std::string GetDetail() const override;
};
