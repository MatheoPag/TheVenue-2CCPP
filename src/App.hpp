#pragma once

#include <memory>
#include <vector>
#include <iostream>
#include <tuple>

#include "Booking.hpp"
#include "Event.hpp"
#include "Room.hpp"

class Data;
int ConvertInputToInt(const std::string& Input, const int& MaxRange);

class App
{
private:
    std::vector<std::unique_ptr<Room>> m_Rooms;
    std::vector<std::unique_ptr<Event>> m_Events;
    std::vector<Booking> m_Bookings;
    bool m_Running = true;
    bool m_RunningAdmin = true;
    Data& m_Data;

public:
    explicit App(Data& DataManager);
    void LoginAdmin();
    void SaveProgramme();
    bool LoadData();
    void Run();
    void LogoAffichage();
    void ShowMenu();
    std::vector<std::pair<Room*,Event*>> ShowProgramme(bool Detailed);
    void BookSeats();
    void AdminMenu();
    void ManageRooms();
    void ManageEvents();
    void ValidateEvent(const Room& TargetRoom, const Event& Candidate, const Event* Ignored) const;
    void ShowAnalysis();
    void AddRoom(std::unique_ptr<Room> NewRoom);
    void Describe() const;
    const std::vector<std::unique_ptr<Room>>& GetRooms() const;
    std::vector<std::pair<Room*,Event*>> GetAndSortEvent(bool Filtred);
    void ModifRoom();
    std::vector<std::unique_ptr<Room>>& GetAndShowRooms();
    std::vector<std::pair<std::string, double>> ComputeRoomBookings() const;
    std::vector<std::pair<std::string, double>> ComputeTypeBookings() const;
    std::vector<std::pair<std::string, double>> ComputeRoomRevenue() const;
    void CreationRoom();
    void ModifiEvent();
    void CreationEvent();
    void ShowAnalysisDetail(const std::string& Title, std::vector<std::pair<std::string, double>> Data, const std::string& Unit);
    void FindEvent();
    void ShowEvent(const std::pair<Room*, Event*>& E) const;

    static double Total(const std::vector<std::pair<std::string, double>>& Data);
    static double Average(const std::vector<std::pair<std::string, double>>& Data);
    static std::pair<std::string, double> Max(const std::vector<std::pair<std::string, double>>& Data);
    static std::pair<std::string, double> Min(const std::vector<std::pair<std::string, double>>& Data);
};
