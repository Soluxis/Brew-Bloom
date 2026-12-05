#pragma once

#include "ShopRenderer.h"
#include "GameData.h"

class ShopManager
{
private:
    ShopRenderer mRenderer;
    GameData mGameData;

    void MainMenu();

public:
    void Run();
};