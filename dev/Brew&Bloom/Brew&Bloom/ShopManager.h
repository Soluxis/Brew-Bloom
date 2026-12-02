#pragma once

#include "ShopRenderer.h"

class ShopManager
{
private:
    ShopRenderer mRenderer;

    void MainMenu();

public:
    void Run();
};