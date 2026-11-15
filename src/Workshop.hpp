#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"

class Workshop : public Event
{
private:
    std::string m_Host;
    std::string m_Level;
    std::size_t m_SetupDuration;

    void CheckWorkshopRules() const;

public:
    Workshop();

    void Validate() const override;
    std::unique_ptr<Event> Clone() const override;
    std::vector<std::string> GetParameters() const override;
    std::string GetParameter(const std::string& Name) const override;
    bool SetParameter(const std::string& Name, const std::string& Value) override;
    bool IsSavedAsMinutes(const std::string& Name) const override;
    std::size_t GetOccupiedStart() const override;
    std::string GetType() const override;
    std::string GetExtraRawInfos() const override;
    std::string GetDetail() const override;
};
