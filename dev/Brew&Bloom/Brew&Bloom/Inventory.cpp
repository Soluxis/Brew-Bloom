#include "Inventory.h"
#include <algorithm>
#include <limits>

// ========================================
// INITIALIZATION AND RESET
// ========================================
void Inventory::Initialize(const GameData& gameData)
{
    mItems.clear();
    mValidPotionIds.clear();
    for (const Ingredient& ingredient : gameData.GetIngredients())
        mItems.push_back({ ingredient.GetId(), 0, 0 });
    for (const Potion& potion : gameData.GetPotions())
        mValidPotionIds.push_back(potion.GetId());
    Reset();
}

void Inventory::Reset()
{
    for (InventoryItem& item : mItems)
    {
        item.seedQuantity = 0;
        item.ingredientQuantity = 0;
    }
    mPotions.clear();
    mNextPotionInstanceId = 1;
}

// ========================================
// INGREDIENT LOOKUP
// ========================================
InventoryItem* Inventory::FindItem(int ingredientId)
{
    for (InventoryItem& item : mItems)
    {
        if (item.ingredientId == ingredientId)
            return &item;
    }
    return nullptr;
}

const InventoryItem* Inventory::FindItem(int ingredientId) const
{
    for (const InventoryItem& item : mItems)
    {
        if (item.ingredientId == ingredientId)
            return &item;
    }
    return nullptr;
}

// ========================================
// SEEDS
// ========================================
bool Inventory::AddSeeds(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);
    if (item == nullptr || quantity <= 0 || quantity > std::numeric_limits<int>::max() - item->seedQuantity)
        return false;
    item->seedQuantity += quantity;
    return true;
}

bool Inventory::RemoveSeeds(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);
    if (item == nullptr || quantity <= 0 || item->seedQuantity < quantity)
        return false;
    item->seedQuantity -= quantity;
    return true;
}

bool Inventory::HasSeeds(int ingredientId, int quantity) const
{
    return quantity > 0 && GetSeedQuantity(ingredientId) >= quantity;
}

int Inventory::GetSeedQuantity(int ingredientId) const
{
    const InventoryItem* item = FindItem(ingredientId);
    return item == nullptr ? 0 : item->seedQuantity;
}

int Inventory::GetTotalSeeds() const
{
    int total = 0;
    for (const InventoryItem& item : mItems)
    {
        if (item.seedQuantity > std::numeric_limits<int>::max() - total)
            return std::numeric_limits<int>::max();
        total += item.seedQuantity;
    }
    return total;
}

// ========================================
// INGREDIENTS
// ========================================
bool Inventory::AddIngredients(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);
    if (item == nullptr || quantity <= 0 || quantity > std::numeric_limits<int>::max() - item->ingredientQuantity)
        return false;
    item->ingredientQuantity += quantity;
    return true;
}

bool Inventory::RemoveIngredients(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);
    if (item == nullptr || quantity <= 0 || item->ingredientQuantity < quantity)
        return false;
    item->ingredientQuantity -= quantity;
    return true;
}

bool Inventory::HasIngredients(int ingredientId, int quantity) const
{
    return quantity > 0 && GetIngredientQuantity(ingredientId) >= quantity;
}

int Inventory::GetIngredientQuantity(int ingredientId) const
{
    const InventoryItem* item = FindItem(ingredientId);
    return item == nullptr ? 0 : item->ingredientQuantity;
}

int Inventory::GetTotalIngredients() const
{
    int total = 0;
    for (const InventoryItem& item : mItems)
    {
        if (item.ingredientQuantity > std::numeric_limits<int>::max() - total)
            return std::numeric_limits<int>::max();
        total += item.ingredientQuantity;
    }
    return total;
}

const std::vector<InventoryItem>& Inventory::GetItems() const
{
    return mItems;
}

// ========================================
// POTION INVENTORY
// ========================================
int Inventory::AddPotion(int potionId, int quality)
{
    if (quality < 0 || quality > 100 ||
        std::find(mValidPotionIds.begin(), mValidPotionIds.end(), potionId) == mValidPotionIds.end() ||
        mNextPotionInstanceId == std::numeric_limits<int>::max())
        return 0;

    int instanceId = mNextPotionInstanceId;
    mPotions.push_back({ instanceId, potionId, quality });
    ++mNextPotionInstanceId;
    return instanceId;
}

bool Inventory::RemovePotion(int instanceId)
{
    for (auto it = mPotions.begin(); it != mPotions.end(); ++it)
    {
        if (it->instanceId == instanceId)
        {
            mPotions.erase(it);
            return true;
        }
    }
    return false;
}

const PotionInstance* Inventory::GetPotionInstance(int instanceId) const
{
    for (const PotionInstance& potion : mPotions)
    {
        if (potion.instanceId == instanceId)
            return &potion;
    }
    return nullptr;
}

const std::vector<PotionInstance>& Inventory::GetPotions() const
{
    return mPotions;
}

int Inventory::GetPotionQuantity(int potionId) const
{
    int quantity = 0;
    for (const PotionInstance& potion : mPotions)
    {
        if (potion.potionId == potionId)
            ++quantity;
    }
    return quantity;
}

int Inventory::GetTotalPotions() const
{
    return static_cast<int>(mPotions.size());
}
