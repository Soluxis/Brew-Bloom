#include "ShopManager.h"
#include "InputManager.h"

#include <iostream>
#include <string>

// ========================================
// CONSTRUCTOR
// ========================================

ShopManager::ShopManager()
{
    mInventory.Initialize(mGameData);
}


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
            StartNewGame();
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


// ========================================
// START NEW GAME
// ========================================

void ShopManager::StartNewGame()
{
    mInventory.Reset();

    // Starting seeds
    mInventory.AddSeeds(1, 3); // Bloodleaf
    mInventory.AddSeeds(2, 2); // Windroot
    mInventory.AddSeeds(3, 2); // Sunpetal

    mRenderer.ClearScreen();

    mRenderer.ShowMessage("Welcome to Brew & Bloom!");
    mRenderer.ShowMessage("Your starting inventory is ready.");
}