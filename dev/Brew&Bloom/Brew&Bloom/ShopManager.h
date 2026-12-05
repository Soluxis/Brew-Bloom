#pragma once

#include "ShopRenderer.h"
#include "GameData.h"
#include "Inventory.h"

class ShopManager
{
private:
    ShopRenderer mRenderer;
    GameData mGameData;
    Inventory mInventory;

    void MainMenu();
    void StartNewGame();

public:
    ShopManager();

    void Run();
};