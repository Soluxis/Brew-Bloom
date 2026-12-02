#include "InputManager.h"

#include <iostream>
#include <string>
#include <stdexcept>

// ========================================
// MENU INPUT VALIDATION
// ========================================

int InputManager::GetMenuChoice(int minimum, int maximum)
{
    std::string input;

    while (true)
    {
        std::cout << "  Select an option: ";

        if (!std::getline(std::cin, input))
        {
            return minimum;
        }

        try
        {
            std::size_t processedCharacters = 0;

            int choice = std::stoi(input, &processedCharacters);

            if (processedCharacters != input.length())
            {
                std::cout << "  Please enter a valid number.\n";
                continue;
            }

            if (choice < minimum || choice > maximum)
            {
                std::cout << "  Please enter a number between "
                    << minimum << " and " << maximum << ".\n";
                continue;
            }

            return choice;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "  Please enter a valid number.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "  Number is out of range.\n";
        }
    }
}


// ========================================
// WAIT FOR ENTER
// ========================================

void InputManager::WaitForEnter()
{
    std::string input;

    std::cout << "\n  Press Enter to continue...";
    std::getline(std::cin, input);
}