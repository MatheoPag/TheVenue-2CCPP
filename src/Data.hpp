#pragma once
#include "App.hpp"
#include <iostream>
#include <fstream>

class Data {
private:
    std::string m_Filepath;
    bool file_existe();
public:
    Data(std::string filepath);
    void load(App& app);
    bool save(const App& app);
};
