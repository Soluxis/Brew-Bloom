#include "ShopManager.h"
#include "InputManager.h"

#include <iostream>
#include <string>
#include <algorithm>

// ========================================
// CONSTRUCTOR
// ========================================

ShopManager::ShopManager()
    : mGold(100),
    mDay(1),
    mShopLevel(1),
    mCurrentTime(DAY_START),
    mCurrentStation(Station::Counter)
{
    mInventory.Initialize(mGameData);
    mGarden.Initialize(4);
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
    mCurrentTime = DAY_START;

    mCurrentStation = Station::Counter;

    // Reset inventory and garden
    mInventory.Reset();
    mGarden.Initialize(4);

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

        bool atGarden =
            mCurrentStation == Station::Garden;

        mRenderer.ShowStationNavigation(
            atStorage,
            atGarden
        );

        // Determine available menu options
        int maximumChoice = 5;

        if (atStorage)
        {
            maximumChoice = 6;
        }
        else if (atGarden)
        {
            maximumChoice = 7;
        }

        int choice = InputManager::GetMenuChoice(
            0,
            maximumChoice
        );

        // Handle closed input stream
        if (std::cin.eof() || std::cin.fail())
        {
            return;
        }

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
            Wait();
            break;

        case 6:
            if (atStorage)
            {
                InspectIngredient();
            }
            else if (atGarden)
            {
                PlantSeed();
            }

            break;

        case 7:
            if (atGarden)
            {
                HarvestCrop();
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
        mRenderer.ShowCounter(
            mCurrentTime,
            SHOP_OPEN,
            SHOP_CLOSE,
            DAY_END
        );
        break;

    case Station::Garden:
        mRenderer.ShowGarden(
            mGarden,
            mGameData
        );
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
// CHECK AVAILABLE TIME
// ========================================

bool ShopManager::CanAdvanceTime(int minutes) const
{
    if (minutes <= 0)
    {
        return false;
    }

    return minutes <= DAY_END - mCurrentTime;
}


// ========================================
// ADVANCE TIME
// ========================================

void ShopManager::AdvanceTime(
    int minutes,
    int excludedPlotId
)
{
    if (!CanAdvanceTime(minutes))
    {
        return;
    }

    // Update shop clock
    mCurrentTime += minutes;

    // Update garden
    mGarden.UpdateGrowth(
        minutes,
        mGameData,
        excludedPlotId
    );

    // Future systems:
    // Update brewing progress
    // Update customer patience
    // Process customer arrivals
}


// ========================================
// WAIT
// ========================================

void ShopManager::Wait()
{
    if (mCurrentTime >= DAY_END)
    {
        mRenderer.ShowMessage(
            "The day has already ended!"
        );

        InputManager::WaitForEnter();
        return;
    }

    int remainingTime =
        DAY_END - mCurrentTime;

    int minutesToWait =
        std::min(WAIT_TIME, remainingTime);

    int previousMatureCount =
        mGarden.GetMaturePlotCount(mGameData);

    AdvanceTime(minutesToWait);

    mRenderer.ShowMessage(
        std::to_string(minutesToWait) +
        " minutes have passed."
    );

    int newlyMature =
        mGarden.GetMaturePlotCount(mGameData) -
        previousMatureCount;

    if (newlyMature > 0)
    {
        mRenderer.ShowMessage(
            std::to_string(newlyMature) +
            " crop(s) are now ready to harvest!"
        );
    }

    if (mCurrentTime >= DAY_END)
    {
        mRenderer.ShowMessage(
            "The workday has ended."
        );

        mRenderer.ShowMessage(
            "Day transitions are coming soon!"
        );
    }

    InputManager::WaitForEnter();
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


// ========================================
// PLANT SEED
// ========================================

void ShopManager::PlantSeed()
{
    // Check available time
    if (!CanAdvanceTime(PLANT_TIME))
    {
        mRenderer.ShowMessage(
            "There is not enough time left to plant!"
        );

        InputManager::WaitForEnter();
        return;
    }

    // Check for available plots
    if (mGarden.GetAvailablePlotCount() == 0)
    {
        mRenderer.ShowMessage(
            "All garden plots are occupied!"
        );

        InputManager::WaitForEnter();
        return;
    }

    // Check for available seeds
    if (mInventory.GetTotalSeeds() == 0)
    {
        mRenderer.ShowMessage(
            "You do not have any seeds to plant!"
        );

        InputManager::WaitForEnter();
        return;
    }


    // ========================================
    // SELECT PLOT
    // ========================================

    mRenderer.ClearScreen();

    mRenderer.ShowShopHeader(
        mDay,
        mCurrentTime,
        mShopLevel,
        mGold
    );

    mRenderer.ShowPlotSelection(
        mGarden,
        mGameData
    );

    int plotId = InputManager::GetMenuChoice(
        0,
        mGarden.GetPlotCount()
    );

    if (plotId == 0)
    {
        return;
    }

    const GardenPlot* plot =
        mGarden.GetPlot(plotId);

    if (plot == nullptr || !plot->IsEmpty())
    {
        mRenderer.ShowMessage(
            "That plot is already occupied!"
        );

        InputManager::WaitForEnter();
        return;
    }


    // ========================================
    // SELECT SEED
    // ========================================

    mRenderer.ClearScreen();

    mRenderer.ShowShopHeader(
        mDay,
        mCurrentTime,
        mShopLevel,
        mGold
    );

    mRenderer.ShowSeedSelection(
        mGameData,
        mInventory,
        plotId
    );

    int ingredientId = InputManager::GetMenuChoice(
        0,
        mGameData.GetIngredientCount()
    );

    if (ingredientId == 0)
    {
        return;
    }

    const Ingredient* ingredient =
        mGameData.GetIngredient(ingredientId);

    if (ingredient == nullptr)
    {
        mRenderer.ShowMessage(
            "Invalid ingredient selected."
        );

        InputManager::WaitForEnter();
        return;
    }

    if (!mInventory.HasSeeds(ingredientId, 1))
    {
        mRenderer.ShowMessage(
            "You do not own any of those seeds!"
        );

        InputManager::WaitForEnter();
        return;
    }


    // ========================================
    // COMPLETE PLANTING
    // ========================================

    if (mGarden.PlantSeed(
        plotId,
        ingredientId,
        mGameData,
        mInventory
    ))
    {
        int previousMatureCount =
            mGarden.GetMaturePlotCount(mGameData);

        // Advance time without growing the new crop
        AdvanceTime(PLANT_TIME, plotId);

        mRenderer.ShowMessage(
            ingredient->GetName() +
            " successfully planted in Plot " +
            std::to_string(plotId) + "!"
        );

        mRenderer.ShowMessage(
            std::to_string(PLANT_TIME) +
            " minutes have passed."
        );

        int newlyMature =
            mGarden.GetMaturePlotCount(mGameData) -
            previousMatureCount;

        if (newlyMature > 0)
        {
            mRenderer.ShowMessage(
                std::to_string(newlyMature) +
                " crop(s) are now ready to harvest!"
            );
        }
    }
    else
    {
        mRenderer.ShowMessage(
            "Unable to plant the selected seed."
        );
    }

    InputManager::WaitForEnter();
}

// ========================================
// HARVEST CROP
// ========================================

void ShopManager::HarvestCrop()
{
    // Check available time
    if (!CanAdvanceTime(HARVEST_TIME))
    {
        mRenderer.ShowMessage(
            "There is not enough time left to harvest!"
        );

        InputManager::WaitForEnter();
        return;
    }

    // Check for mature crops
    if (mGarden.GetMaturePlotCount(mGameData) == 0)
    {
        mRenderer.ShowMessage(
            "There are no crops ready to harvest!"
        );

        InputManager::WaitForEnter();
        return;
    }


    // ========================================
    // SELECT CROP
    // ========================================

    mRenderer.ClearScreen();

    mRenderer.ShowShopHeader(
        mDay,
        mCurrentTime,
        mShopLevel,
        mGold
    );

    mRenderer.ShowHarvestSelection(
        mGarden,
        mGameData
    );

    int plotId = InputManager::GetMenuChoice(
        0,
        mGarden.GetPlotCount()
    );

    if (plotId == 0)
    {
        return;
    }


    // ========================================
    // VALIDATE CROP
    // ========================================

    const GardenPlot* plot =
        mGarden.GetPlot(plotId);

    if (plot == nullptr || plot->IsEmpty())
    {
        mRenderer.ShowMessage(
            "There is nothing planted in that plot!"
        );

        InputManager::WaitForEnter();
        return;
    }

    const Ingredient* ingredient =
        mGameData.GetIngredient(
            plot->GetIngredientId()
        );

    if (ingredient == nullptr)
    {
        mRenderer.ShowMessage(
            "Invalid ingredient definition."
        );

        InputManager::WaitForEnter();
        return;
    }

    if (!plot->IsMature(
        ingredient->GetGrowthTime()
    ))
    {
        int remainingGrowth =
            ingredient->GetGrowthTime() -
            plot->GetGrowthProgress();

        mRenderer.ShowMessage(
            ingredient->GetName() +
            " is not ready to harvest!"
        );

        mRenderer.ShowMessage(
            std::to_string(remainingGrowth) +
            " minutes of growth remaining."
        );

        InputManager::WaitForEnter();
        return;
    }


    // ========================================
    // COMPLETE HARVEST
    // ========================================

    if (mGarden.HarvestCrop(
        plotId,
        mGameData,
        mInventory
    ))
    {
        // Count mature crops after removing
        // the harvested crop
        int previousMatureCount =
            mGarden.GetMaturePlotCount(mGameData);

        // Advance time and grow remaining crops
        AdvanceTime(HARVEST_TIME);

        mRenderer.ShowMessage(
            "Successfully harvested " +
            std::to_string(
                ingredient->GetHarvestYield()
            ) +
            " " +
            ingredient->GetName() +
            "!"
        );

        mRenderer.ShowMessage(
            "Ingredients added to Storage."
        );

        mRenderer.ShowMessage(
            "Plot " +
            std::to_string(plotId) +
            " is now available."
        );

        mRenderer.ShowMessage(
            std::to_string(HARVEST_TIME) +
            " minutes have passed."
        );

        // Notify player of newly mature crops
        int newlyMature =
            mGarden.GetMaturePlotCount(mGameData) -
            previousMatureCount;

        if (newlyMature > 0)
        {
            mRenderer.ShowMessage(
                std::to_string(newlyMature) +
                " additional crop(s) are now "
                "ready to harvest!"
            );
        }
    }
    else
    {
        mRenderer.ShowMessage(
            "Unable to harvest the selected crop."
        );
    }

    InputManager::WaitForEnter();
}