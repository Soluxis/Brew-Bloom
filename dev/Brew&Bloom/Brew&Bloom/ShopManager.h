#pragma once

#include "ShopRenderer.h"
#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"
#include "Menu.h"

#include <functional>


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

    // Shop hours
    static constexpr int DAY_START = 420;
    static constexpr int SHOP_OPEN = 480;
    static constexpr int SHOP_CLOSE = 960;
    static constexpr int DAY_END = 1020;

    // Action durations
    static constexpr int PLANT_TIME = 5;
    static constexpr int HARVEST_TIME = 5;
    static constexpr int WAIT_TIME = 10;

    // Shop information
    int mGold;
    int mDay;
    int mShopLevel;
    int mCurrentTime;

    Station mCurrentStation;

    // Game flow
    void MainMenu();
    void StartNewGame();
    void ShopLoop();

    // Interactive menus
    int RunMenu(
        Menu& menu,
        const std::function<void()>& renderScreen,
        int cancelId = -1
    );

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

    // Station actions
    void InspectIngredient();
    void PlantSeed();
    void HarvestCrop();

    int SelectGardenPlot(bool harvesting);

public:
    ShopManager();

    void Run();
};