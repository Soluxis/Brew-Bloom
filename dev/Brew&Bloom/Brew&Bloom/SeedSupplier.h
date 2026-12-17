#pragma once

#include "GameData.h"
#include "Inventory.h"

struct SeedPurchaseResult
{
    int ingredientId = 0;
    int quantity = 0;
    int totalCost = 0;
    int goldRemaining = 0;
};

class SeedSupplier
{
public:
    static constexpr int MAX_PURCHASE_QUANTITY = 10;
    static constexpr int PURCHASE_TIME = 5;

    static int GetRequiredLevel(Rarity rarity);

    static int GetMaxPurchasable(const Ingredient& ingredient,
        const Inventory& inventory, int shopLevel, int gold);

    static bool PurchaseSeeds(int ingredientId, int quantity,
        const GameData& gameData, Inventory& inventory, int shopLevel,
        int& gold, SeedPurchaseResult& result);
};
