#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.hpp"
#include "Time.hpp"

class Concert : public Event
{
private:
    std::string m_MusicType;
    Time m_SoundCheckTime;
    int m_SoundCheckDuration;

public:
    bool validate() const override;
    std::unique_ptr<Event> clone() const override;
    std::vector<std::string> getParameters() const override;
    bool setParameter(const std::string& name, const std::string& value) override;
    void display() const override;
};
