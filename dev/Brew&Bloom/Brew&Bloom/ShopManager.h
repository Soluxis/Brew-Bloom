#pragma once

#include "ShopRenderer.h"
#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"

enum class Station
{
    Counter,
    Garden,
    Brewing,
    Storage
};

class ShopManager
{
private:
    ShopRenderer mRenderer;
    GameData mGameData;
    Inventory mInventory;
    Garden mGarden;

    // Time constants
    static constexpr int DAY_START = 420;
    static constexpr int SHOP_OPEN = 480;
    static constexpr int SHOP_CLOSE = 960;
    static constexpr int DAY_END = 1020;

    // Action durations
    static constexpr int PLANT_TIME = 5;
    static constexpr int HARVEST_TIME = 5;
    static constexpr int WAIT_TIME = 10;

    // Shop state
    int mGold;
    int mDay;
    int mShopLevel;
    int mCurrentTime;

    Station mCurrentStation;

    // Main application flow
    void MainMenu();
    void StartNewGame();
    void ShopLoop();

    // Station management
    void RenderCurrentStation();
    void ChangeStation(Station station);

    // Time management
    bool CanAdvanceTime(int minutes) const;

    void AdvanceTime(
        int minutes,
        int excludedPlotId = 0
    );

    void Wait();

    // Storage interactions
    void InspectIngredient();

    // Garden interactions
    void PlantSeed();
    void HarvestCrop();

public:
    ShopManager();

    void Run();
};