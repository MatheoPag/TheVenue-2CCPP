#pragma once
#include <iostream>
#include <fstream>

class App;

class Data {
    private:
        std::string m_Filepath;
        bool SaveExist();
    public:
        explicit Data(const std::string& Filepath);
        void Load(App& TargetApp);
        bool Save(const App& TargetApp);
        void InitSave(App& TargetApp);
};
