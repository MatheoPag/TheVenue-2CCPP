#include "iostream"
#include "Data.hpp"
#include "App.hpp"
#include <memory> 

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    std::unique_ptr<Data> data = std::make_unique<Data>("save.txt");
    std::unique_ptr<App> app = std::make_unique<App>(*data);

    app->LoadData();
    app->run();
    app->SaveProgramme();
    return 0;
}
