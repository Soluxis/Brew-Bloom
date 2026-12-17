#include "SeedSupplier.h"

#include <algorithm>
#include <limits>

// ========================================
// SEED AVAILABILITY
// ========================================
int SeedSupplier::GetRequiredLevel(Rarity rarity)
{
    switch (rarity)
    {
    case Rarity::Common: return 1;
    case Rarity::Uncommon: return 2;
    case Rarity::Rare: return 3;
    default: return -1;
    }
}

// ========================================
// MAXIMUM AFFORDABLE QUANTITY
// ========================================
int SeedSupplier::GetMaxPurchasable(const Ingredient& ingredient,
    const Inventory& inventory, int shopLevel, int gold)
{
    int requiredLevel = GetRequiredLevel(ingredient.GetRarity());
    int cost = ingredient.GetSeedCost();

    if (requiredLevel < 1 || shopLevel < requiredLevel ||
        cost <= 0 || gold < cost)
    {
        return 0;
    }

    // Ensure the ingredient exists in this inventory.
    bool found = false;
    for (const InventoryItem& item : inventory.GetItems())
    {
        if (item.ingredientId == ingredient.GetId())
        {
            found = true;
            break;
        }
    }

    if (!found)
    {
        return 0;
    }

    int affordable = gold / cost;
    int owned = inventory.GetSeedQuantity(ingredient.GetId());
    int availableSpace = (std::numeric_limits<int>::max)() - owned;

    return (std::min)(MAX_PURCHASE_QUANTITY,
        (std::min)(affordable, availableSpace));
}

// ========================================
// PURCHASE SEEDS
// ========================================
bool SeedSupplier::PurchaseSeeds(int ingredientId, int quantity,
    const GameData& gameData, Inventory& inventory, int shopLevel,
    int& gold, SeedPurchaseResult& result)
{
    result = SeedPurchaseResult{};

    const Ingredient* ingredient = gameData.GetIngredient(ingredientId);

    if (ingredient == nullptr || quantity <= 0 ||
        quantity > GetMaxPurchasable(*ingredient, inventory, shopLevel, gold))
    {
        return false;
    }

    // The affordability check guarantees this multiplication fits in int.
    int totalCost = ingredient->GetSeedCost() * quantity;

    // Do not deduct gold if inventory rejects the seeds.
    if (!inventory.AddSeeds(ingredientId, quantity))
    {
        return false;
    }

    gold -= totalCost;

    result.ingredientId = ingredientId;
    result.quantity = quantity;
    result.totalCost = totalCost;
    result.goldRemaining = gold;

    return true;
}
