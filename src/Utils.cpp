#include <iostream>
#include "Utils.hpp"
#include "CustomError.hpp"

int ConvertInputToInt(const std::string &Input, const int &MaxRange) {
    int IntChoice = 0;
    try {
        size_t Pos = 0;
        IntChoice = std::stoi(Input, &Pos);

        // Verify if all the string is integer
        if (Pos != Input.size()) {
            throw UnknownTypeError("Le choix doit etre un entier.");
        }

        if (IntChoice < 1) {
            throw InvalideArg("Le nombre doit etre superieur a 0.");
        }

        if (MaxRange > 0 && IntChoice > MaxRange) {
            throw InvalideArg("Le choix doit etre compris entre 1 et " + std::to_string(MaxRange));
        }

    } catch (const std::invalid_argument&) { // stoi error : if no integer in string
        std::cerr << "Erreur : le choix doit etre un entier.\n";
        IntChoice = 0;
    } catch (const std::out_of_range&) { // stoi error : if int but more than 32bits 
        std::cerr << "Erreur : nombre trop grand.\n";
        IntChoice = 0;
    } catch (const UnknownTypeError& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        IntChoice = 0;
    } catch (const InvalideArg& e) {
        std::cerr << "Erreur : " << e.what() << "\n";
        IntChoice = 0;
    }
    return IntChoice;
}

std::string MinutesToHour(std::size_t Minutes) {
    std::size_t Heures = Minutes / 60;
    std::size_t Min = Minutes % 60;

    std::string Result = std::to_string(Heures) + "h";

    if (Min < 10) {
        Result += "0";
    }
    Result += std::to_string(Min);

    return Result;
}