#pragma once
#include "GameData.h"
#include "PotionInstance.h"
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
    friend class SaveManager;

    std::vector<InventoryItem> mItems;
    std::vector<PotionInstance> mPotions;
    std::vector<int> mValidPotionIds;
    int mNextPotionInstanceId = 1;
    InventoryItem* FindItem(int ingredientId);
    const InventoryItem* FindItem(int ingredientId) const;
public:
    void Initialize(const GameData& gameData);
    void Reset();
    bool AddSeeds(int ingredientId, int quantity);
    bool RemoveSeeds(int ingredientId, int quantity);
    bool HasSeeds(int ingredientId, int quantity) const;
    int GetSeedQuantity(int ingredientId) const;
    bool AddIngredients(int ingredientId, int quantity);
    bool RemoveIngredients(int ingredientId, int quantity);
    bool HasIngredients(int ingredientId, int quantity) const;
    int GetIngredientQuantity(int ingredientId) const;
    const std::vector<InventoryItem>& GetItems() const;
    int GetTotalSeeds() const;
    int GetTotalIngredients() const;

    // Potion inventory
    int AddPotion(int potionId, int quality);
    bool RemovePotion(int instanceId);
    const PotionInstance* GetPotionInstance(int instanceId) const;
    const std::vector<PotionInstance>& GetPotions() const;
    int GetPotionQuantity(int potionId) const;
    int GetTotalPotions() const;
};
