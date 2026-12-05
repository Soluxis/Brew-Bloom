#include "Inventory.h"

#include <limits>

// ========================================
// INITIALIZATION
// ========================================

void Inventory::Initialize(const GameData& gameData)
{
    mItems.clear();

    for (const Ingredient& ingredient : gameData.GetIngredients())
    {
        InventoryItem item;

        item.ingredientId = ingredient.GetId();
        item.seedQuantity = 0;
        item.ingredientQuantity = 0;

        mItems.push_back(item);
    }
}


// ========================================
// RESET INVENTORY
// ========================================

void Inventory::Reset()
{
    for (InventoryItem& item : mItems)
    {
        item.seedQuantity = 0;
        item.ingredientQuantity = 0;
    }
}


// ========================================
// FIND INVENTORY ITEM
// ========================================

InventoryItem* Inventory::FindItem(int ingredientId)
{
    for (InventoryItem& item : mItems)
    {
        if (item.ingredientId == ingredientId)
        {
            return &item;
        }
    }

    return nullptr;
}

const InventoryItem* Inventory::FindItem(int ingredientId) const
{
    for (const InventoryItem& item : mItems)
    {
        if (item.ingredientId == ingredientId)
        {
            return &item;
        }
    }

    return nullptr;
}


// ========================================
// ADD SEEDS
// ========================================

bool Inventory::AddSeeds(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    if (quantity > std::numeric_limits<int>::max()
        - item->seedQuantity)
    {
        return false;
    }

    item->seedQuantity += quantity;

    return true;
}


// ========================================
// REMOVE SEEDS
// ========================================

bool Inventory::RemoveSeeds(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    if (item->seedQuantity < quantity)
    {
        return false;
    }

    item->seedQuantity -= quantity;

    return true;
}


// ========================================
// CHECK SEED QUANTITY
// ========================================

bool Inventory::HasSeeds(int ingredientId, int quantity) const
{
    const InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    return item->seedQuantity >= quantity;
}

int Inventory::GetSeedQuantity(int ingredientId) const
{
    const InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr)
    {
        return 0;
    }

    return item->seedQuantity;
}


// ========================================
// ADD INGREDIENTS
// ========================================

bool Inventory::AddIngredients(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    if (quantity > std::numeric_limits<int>::max()
        - item->ingredientQuantity)
    {
        return false;
    }

    item->ingredientQuantity += quantity;

    return true;
}


// ========================================
// REMOVE INGREDIENTS
// ========================================

bool Inventory::RemoveIngredients(int ingredientId, int quantity)
{
    InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    if (item->ingredientQuantity < quantity)
    {
        return false;
    }

    item->ingredientQuantity -= quantity;

    return true;
}


// ========================================
// CHECK INGREDIENT QUANTITY
// ========================================

bool Inventory::HasIngredients(int ingredientId, int quantity) const
{
    const InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr || quantity <= 0)
    {
        return false;
    }

    return item->ingredientQuantity >= quantity;
}

int Inventory::GetIngredientQuantity(int ingredientId) const
{
    const InventoryItem* item = FindItem(ingredientId);

    if (item == nullptr)
    {
        return 0;
    }

    return item->ingredientQuantity;
}


// ========================================
// GET INVENTORY ITEMS
// ========================================

const std::vector<InventoryItem>& Inventory::GetItems() const
{
    return mItems;
}


// ========================================
// GET INVENTORY TOTALS
// ========================================

int Inventory::GetTotalSeeds() const
{
    int total = 0;

    for (const InventoryItem& item : mItems)
    {
        if (item.seedQuantity > std::numeric_limits<int>::max() - total)
        {
            return std::numeric_limits<int>::max();
        }

        total += item.seedQuantity;
    }

    return total;
}

int Inventory::GetTotalIngredients() const
{
    int total = 0;

    for (const InventoryItem& item : mItems)
    {
        if (item.ingredientQuantity > std::numeric_limits<int>::max() - total)
        {
            return std::numeric_limits<int>::max();
        }

        total += item.ingredientQuantity;
    }

    return total;
}