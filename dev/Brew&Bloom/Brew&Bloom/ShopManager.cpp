#include "ShopManager.h"
#include "InputManager.h"

#include <iostream>
#include <string>

// ========================================
// APPLICATION ENTRY
// ========================================

void ShopManager::Run()
{
    MainMenu();
}


// ========================================
// MAIN MENU
// ========================================

void ShopManager::MainMenu()
{
    bool running = true;

    while (running)
    {
        mRenderer.ClearScreen();
        mRenderer.ShowMainMenu();

        int choice = InputManager::GetMenuChoice(0, 3);

        switch (choice)
        {
        case 1:
            mRenderer.ShowMessage("New Game - Coming Soon!");
            break;

        case 2:
            mRenderer.ShowMessage("Continue Game - Coming Soon!");
            break;

        case 3:
            mRenderer.ShowMessage("How to Play - Coming Soon!");
            break;

        case 0:
            running = false;
            break;
        }

        if (running)
        {
            InputManager::WaitForEnter();
        }
    }

    mRenderer.ClearScreen();
    mRenderer.ShowMessage("Thank you for playing Brew & Bloom!");
}