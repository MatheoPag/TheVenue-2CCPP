#include "iostream"
#include "Data.hpp"
#include "App.hpp"
#include <memory> 

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[])
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    const std::string SaveFile = argc > 1 ? argv[1] : "save.txt";
    std::unique_ptr<Data> data = std::make_unique<Data>(SaveFile);
    std::unique_ptr<App> app = std::make_unique<App>(*data);

    if (!app->LoadData()) {
        return 1;
    }
    app->Run();
    app->SaveProgramme();
    return 0;
}
