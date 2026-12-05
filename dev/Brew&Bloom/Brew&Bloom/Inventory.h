#pragma once

#include "GameData.h"

#include <vector>

struct InventoryItem
{
    int ingredientId;
    int seedQuantity;
    int ingredientQuantity;
};

class Inventory
{
private:
    std::vector<InventoryItem> mItems;

    InventoryItem* FindItem(int ingredientId);

    const InventoryItem* FindItem(int ingredientId) const;

public:
    // Initialization
    void Initialize(const GameData& gameData);
    void Reset();

    // Seed management
    bool AddSeeds(int ingredientId, int quantity);
    bool RemoveSeeds(int ingredientId, int quantity);
    bool HasSeeds(int ingredientId, int quantity) const;
    int GetSeedQuantity(int ingredientId) const;

    // Ingredient management
    bool AddIngredients(int ingredientId, int quantity);
    bool RemoveIngredients(int ingredientId, int quantity);
    bool HasIngredients(int ingredientId, int quantity) const;
    int GetIngredientQuantity(int ingredientId) const;

    // Inventory information
    const std::vector<InventoryItem>& GetItems() const;
    int GetTotalSeeds() const;
    int GetTotalIngredients() const;
};