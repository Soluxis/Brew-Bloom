#include "InputManager.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <conio.h>


// ========================================
// GET INPUT ACTION
// ========================================

InputAction InputManager::GetInputAction()
{
    int key = _getch();

    // Handle extended keyboard keys
    if (key == 0 || key == 224)
    {
        int extendedKey = _getch();

        switch (extendedKey)
        {
        case 72:
            return InputAction::Up;

        case 80:
            return InputAction::Down;

        case 75:
            return InputAction::Left;

        case 77:
            return InputAction::Right;

        default:
            return InputAction::None;
        }
    }

    // Handle standard keyboard keys
    switch (key)
    {
    case 'w':
    case 'W':
        return InputAction::Up;

    case 's':
    case 'S':
        return InputAction::Down;

    case 'a':
    case 'A':
        return InputAction::Left;

    case 'd':
    case 'D':
        return InputAction::Right;

    case 13:
        return InputAction::Confirm;

    case 27:
        return InputAction::Cancel;

    default:
        return InputAction::None;
    }
}


// ========================================
// GET MENU CHOICE
// ========================================

int InputManager::GetMenuChoice(
    int minimum,
    int maximum
)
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

            int choice = std::stoi(
                input,
                &processedCharacters
            );

            if (processedCharacters != input.length())
            {
                std::cout
                    << "  Please enter a valid number.\n";

                continue;
            }

            if (choice < minimum || choice > maximum)
            {
                std::cout
                    << "  Please enter a number between "
                    << minimum << " and "
                    << maximum << ".\n";

                continue;
            }

            return choice;
        }
        catch (const std::invalid_argument&)
        {
            std::cout
                << "  Please enter a valid number.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout
                << "  Number is out of range.\n";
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