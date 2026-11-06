#include "iostream"
#include "App.hpp"

int main()
{
    std::unique_ptr<App> app;
    std::cout << "Bienvenue sur The Venue!\n" ;
    app->showMenu();
    return 0;
}
