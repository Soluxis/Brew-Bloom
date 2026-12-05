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

    // Garden interactions
    void PlantSeed();

public:
    ShopManager();

    void Run();
};