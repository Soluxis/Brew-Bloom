#pragma once

#include "ShopRenderer.h"
#include "GameData.h"
#include "Inventory.h"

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

    // Storage interactions
    void InspectIngredient();

public:
    ShopManager();

    void Run();
};