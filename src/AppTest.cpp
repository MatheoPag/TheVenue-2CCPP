#include "App.hpp"
#include <vector>
int main()
{   int nb_failed = 0;
    int nb_check = 0;
    std::cout << "Check for ConvertInputToInt()\n";
    std::vector<std::string> possible_case = {"1","2","3","4"};
    int MaxRange = static_cast<int>(possible_case.size());

    std::cout << "Classic check :\n";
    for (std::size_t i = 0; i < possible_case.size(); i++) {
        int Result = ConvertInputToInt(possible_case[i], MaxRange);
        if (Result == static_cast<int>(i + 1)) {
            std::cout << "[PASS] ";
        } else {
            std::cout << "[FAILED] ";
            nb_failed++;
        };
        std::cout << "ConvertInputToInt(" << possible_case[i] << ", " << MaxRange << ") == " << static_cast<int>(i + 1) << "\n";
        nb_check++;
    }

    std::cout << "\nError check :\n";

    std::vector<std::string> error_cases = {
        // Out of range
        "0", "5", "-10",

        // Invalid types
        "hello", "123hello", "hello123", "2.5",

        // Empty and return code
        "", " ", "2\n",

        // Integer overflow
        "-999999999999999999999999",
        "999999999999999999999999"
    };

    for (const std::string& Input : error_cases) {
        int Result = ConvertInputToInt(Input, MaxRange);

        if (Result == 0) {
            std::cout << "[PASS] ";
        } else {
            std::cout << "[FAILED] ";
            nb_failed++;
        }

        std::cout << "ConvertInputToInt(\"" << Input
                << "\", " << MaxRange << ") == 0\n";
        nb_check++;
    }

    std::cout << "\nCount of failed check : " << nb_failed << " (" << nb_check-nb_failed << "/" << nb_check << " passed)";

    return 0;
}
