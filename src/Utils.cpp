#include <iostream>
#include "Utils.hpp"
#include "CustomError.hpp"

std::size_t ConvertToSizeT(const std::string& Value, const std::string& FieldName) {
    // 9 digits always fit in an int, so std::stoi can never overflow
    const std::size_t MaxDigits = 9;
    const std::string ErrorMessage = FieldName + " is not a valid number [" + Value + "]";

    if (Value.empty() || Value.size() > MaxDigits) {
        throw InvalideArg{ErrorMessage};
    }
    // refuse "-50", "120min", "dix-neuf"
    for (const char Character : Value) {
        if (Character < '0' || Character > '9') {
            throw InvalideArg{ErrorMessage};
        }
    }
    return static_cast<std::size_t>(std::stoi(Value));
}

double ConvertToPrice(const std::string& Value, const std::string& FieldName) {
    // 9 digits always fit in a double without losing precision
    const std::size_t MaxDigits = 9;
    // The save file writes prices with 2 decimals: a third one would not be read back as it was
    const std::size_t MaxDecimals = 2;
    const std::string ErrorMessage = FieldName + " is not a valid price [" + Value + "]";

    const std::size_t DotPosition = Value.find('.');
    const bool HasDecimals = DotPosition != std::string::npos;
    const std::string IntegerPart = Value.substr(0, DotPosition);
    const std::string DecimalPart = HasDecimals ? Value.substr(DotPosition + 1) : std::string{};

    if (IntegerPart.empty() || IntegerPart.size() > MaxDigits) {
        throw InvalideArg{ErrorMessage};
    }
    if (HasDecimals && (DecimalPart.empty() || DecimalPart.size() > MaxDecimals)) {
        throw InvalideArg{ErrorMessage};
    }
    // Checking the characters first refuses "-5", "15euros", "nan", "inf" and "1e3",
    // that std::stod alone would accept
    for (const char Character : IntegerPart + DecimalPart) {
        if (Character < '0' || Character > '9') {
            throw InvalideArg{ErrorMessage};
        }
    }
    return std::stod(Value);
}

void CheckTextField(const std::string& Value, const std::string& FieldName) {
    if (Value.find_first_not_of(" \t") == std::string::npos) {
        throw InvalideArg{FieldName + " must not be empty"};
    }
    // ';' is the field separator of the save file
    if (Value.find(';') != std::string::npos) {
        throw InvalideArg{FieldName + " must not contain ';' [" + Value + "]"};
    }
}

void CheckDate(const std::string& Value, const std::string& FieldName) {
    const std::string ErrorMessage = FieldName + " is not a valid date YYYY-MM-DD [" + Value + "]";

    if (Value.size() != 10 || Value[4] != '-' || Value[7] != '-') {
        throw InvalideArg{ErrorMessage};
    }
    for (std::size_t i = 0; i < Value.size(); i++) {
        if (i != 4 && i != 7 && (Value[i] < '0' || Value[i] > '9')) {
            throw InvalideArg{ErrorMessage};
        }
    }

    const int Year = std::stoi(Value.substr(0, 4));
    const int Month = std::stoi(Value.substr(5, 2));
    const int Day = std::stoi(Value.substr(8, 2));
    // Number of days in the month
    int MaxDay = 31;
    if (Month == 4 || Month == 6 || Month == 9 || Month == 11) {
        MaxDay = 30;
    } else if (Month == 2) {
        // Leap year: every 4 years, except every 100 years, except every 400 years
        if ((Year % 4 == 0 && Year % 100 != 0) || Year % 400 == 0) {
            MaxDay = 29;
        } else {
            MaxDay = 28;
        }
    }

    if (Month < 1 || Month > 12 || Day < 1 || Day > MaxDay) {
        throw InvalideArg{ErrorMessage};
    }
}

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

std::size_t HourToMinutes(const std::string& Value, const std::string& FieldName) {
    const std::string ErrorMessage = FieldName + " is not a valid hour like 20h30 [" + Value + "]";

    const std::size_t HPosition = Value.find('h');
    if (HPosition == std::string::npos) {
        throw InvalideArg{ErrorMessage};
    }
    const std::string HourPart = Value.substr(0, HPosition);
    const std::string MinutePart = Value.substr(HPosition + 1);

    // "20h5" is refused: MinutesToHour always writes the minutes with 2 digits
    if (HourPart.empty() || HourPart.size() > 2 || (!MinutePart.empty() && MinutePart.size() != 2)) {
        throw InvalideArg{ErrorMessage};
    }
    for (const char Character : HourPart + MinutePart) {
        if (Character < '0' || Character > '9') {
            throw InvalideArg{ErrorMessage};
        }
    }
    const std::size_t Minutes = MinutePart.empty() ? 0 : static_cast<std::size_t>(std::stoi(MinutePart));
    if (Minutes >= 60) {
        throw InvalideArg{ErrorMessage};
    }
    return static_cast<std::size_t>(std::stoi(HourPart)) * 60 + Minutes;
}

int GetTerminalHeight() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi{};

    if (!GetConsoleScreenBufferInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &csbi
    )) {
        return -1;
    }

    return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
#else
    winsize w{};

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
        return -1;
    }

    return w.ws_row;
#endif
}

void ClearScreen(){
    std::cout << "\033[" << GetTerminalHeight() << "S\033[H" << std::flush;
}

