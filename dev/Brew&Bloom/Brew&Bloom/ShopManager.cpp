#include "ShopManager.h"
#include "InputManager.h"

#include <iostream>
#include <string>

// ========================================
// CONSTRUCTOR
// ========================================

ShopManager::ShopManager()
    : mGold(100),
    mDay(1),
    mShopLevel(1),
    mCurrentTime(420),
    mCurrentStation(Station::Counter)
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
            mRenderer.ShowMessage(
                "Continue Game - Coming Soon!"
            );

            InputManager::WaitForEnter();
            break;

        case 3:
            mRenderer.ClearScreen();
            mRenderer.ShowHowToPlay();

            InputManager::WaitForEnter();
            break;

        case 0:
            running = false;
            break;
        }
    }

    mRenderer.ClearScreen();

    mRenderer.ShowMessage(
        "Thank you for playing Brew & Bloom!"
    );
}


// ========================================
// START NEW GAME
// ========================================

void ShopManager::StartNewGame()
{
    // Reset shop state
    mGold = 100;
    mDay = 1;
    mShopLevel = 1;
    mCurrentTime = 420;

    mCurrentStation = Station::Counter;

    // Reset inventory
    mInventory.Reset();

    // Starting seeds
    mInventory.AddSeeds(1, 3); // Bloodleaf
    mInventory.AddSeeds(2, 2); // Windroot
    mInventory.AddSeeds(3, 2); // Sunpetal

    // Enter gameplay
    ShopLoop();
}


// ========================================
// MAIN SHOP LOOP
// ========================================

void ShopManager::ShopLoop()
{
    bool playing = true;

    while (playing)
    {
        mRenderer.ClearScreen();

        mRenderer.ShowShopHeader(
            mDay,
            mCurrentTime,
            mShopLevel,
            mGold
        );

        RenderCurrentStation();

        bool atStorage =
            mCurrentStation == Station::Storage;

        mRenderer.ShowStationNavigation(atStorage);

        int maximumChoice = atStorage ? 5 : 4;

        int choice = InputManager::GetMenuChoice(
            0,
            maximumChoice
        );

        switch (choice)
        {
        case 1:
            ChangeStation(Station::Counter);
            break;

        case 2:
            ChangeStation(Station::Garden);
            break;

        case 3:
            ChangeStation(Station::Brewing);
            break;

        case 4:
            ChangeStation(Station::Storage);
            break;

        case 5:
            if (atStorage)
            {
                InspectIngredient();
            }
            break;

        case 0:
            mRenderer.ShowExitConfirmation();

            if (InputManager::GetMenuChoice(0, 1) == 1)
            {
                playing = false;
            }

            break;
        }
    }
}


// ========================================
// RENDER CURRENT STATION
// ========================================

void ShopManager::RenderCurrentStation()
{
    switch (mCurrentStation)
    {
    case Station::Counter:
        mRenderer.ShowCounter();
        break;

    case Station::Garden:
        mRenderer.ShowGarden();
        break;

    case Station::Brewing:
        mRenderer.ShowBrewing();
        break;

    case Station::Storage:
        mRenderer.ShowStorage(
            mGameData,
            mInventory
        );
        break;
    }
}


// ========================================
// CHANGE STATION
// ========================================

void ShopManager::ChangeStation(Station station)
{
    mCurrentStation = station;
}


// ========================================
// INSPECT INGREDIENT
// ========================================

void ShopManager::InspectIngredient()
{
    mRenderer.ClearScreen();

    mRenderer.ShowShopHeader(
        mDay,
        mCurrentTime,
        mShopLevel,
        mGold
    );

    mRenderer.ShowIngredientSelection(mGameData);

    int choice = InputManager::GetMenuChoice(
        0,
        mGameData.GetIngredientCount()
    );

    if (choice == 0)
    {
        return;
    }

    const Ingredient* ingredient =
        mGameData.GetIngredient(choice);

    if (ingredient == nullptr)
    {
        mRenderer.ShowMessage(
            "Ingredient could not be found."
        );

        InputManager::WaitForEnter();
        return;
    }

    mRenderer.ClearScreen();

    mRenderer.ShowShopHeader(
        mDay,
        mCurrentTime,
        mShopLevel,
        mGold
    );

    mRenderer.ShowIngredientDetails(
        *ingredient,
        mInventory
    );

    InputManager::WaitForEnter();
}