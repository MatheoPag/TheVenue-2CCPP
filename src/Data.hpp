#pragma once
#include "App.hpp"
#include <iostream>
#include <fstream>

class Data {
    private:
        std::string m_Filepath;
        bool SaveExist();
    public:
        explicit Data(const std::string& filepath);
        void load(App& app);
        bool save(const App& app);
        void InitSave(App& app);
};
