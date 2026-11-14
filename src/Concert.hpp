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
    Concert(const std::string& Name, const std::string& EventDate, std::size_t Duration,
            double Price, std::size_t StartTime, std::size_t NbSeats,
            const std::string& MusicType, std::size_t SoundCheckTime, std::size_t SoundCheckDuration);

    void validate() const override;
    std::unique_ptr<Event> clone() const override;
    std::vector<std::string> getParameters() const override;
    std::string getParameter(const std::string& name) const override;
    bool setParameter(const std::string& name, const std::string& value) override;
    void display() const override;
    std::size_t GetOccupiedStart() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    std::string GetDetail() const override;
};
