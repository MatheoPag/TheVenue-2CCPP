#include "iostream"
#include "App.hpp"
#include "Data.hpp"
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

    std::unique_ptr<Data> data = std::make_unique<Data>("save.txt.example");
    std::unique_ptr<App> app = std::make_unique<App>();

    data->load(*app);
    app->Describe();
    std::cout << "Bienvenue sur The Venue!\n";
    app->showMenu();
    return 0;
}
