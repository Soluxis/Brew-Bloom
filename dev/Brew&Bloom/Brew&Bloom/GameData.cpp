#include "GameData.h"

// ========================================
// CONSTRUCTOR
// ========================================

GameData::GameData()
{
    InitializeIngredients();
}


// ========================================
// INGREDIENT DEFINITIONS
// ========================================

void GameData::InitializeIngredients()
{
    // ========================================
    // COMMON INGREDIENTS
    // ========================================

    mIngredients.emplace_back(
        1,
        "Bloodleaf",
        "A crimson medicinal herb known for its restorative properties.",
        Rarity::Common,
        15,
        2,
        4
    );

    mIngredients.emplace_back(
        2,
        "Windroot",
        "A lightweight root infused with natural wind energy.",
        Rarity::Common,
        20,
        3,
        6
    );

    mIngredients.emplace_back(
        3,
        "Sunpetal",
        "A golden flower that absorbs and stores sunlight.",
        Rarity::Common,
        25,
        5,
        8
    );


    // ========================================
    // UNCOMMON INGREDIENTS
    // ========================================

    mIngredients.emplace_back(
        4,
        "Moonbloom",
        "A luminous blue flower containing concentrated magical energy.",
        Rarity::Uncommon,
        30,
        3,
        12
    );

    mIngredients.emplace_back(
        5,
        "Embercap",
        "A fiery mushroom that enhances physical strength.",
        Rarity::Uncommon,
        35,
        2,
        10
    );

    mIngredients.emplace_back(
        6,
        "Frostfern",
        "A crystalline fern with naturally cooling properties.",
        Rarity::Uncommon,
        45,
        4,
        16
    );


    // ========================================
    // RARE INGREDIENTS
    // ========================================

    mIngredients.emplace_back(
        7,
        "Shadowmoss",
        "A mysterious moss that suppresses light and magical presence.",
        Rarity::Rare,
        50,
        2,
        20
    );

    mIngredients.emplace_back(
        8,
        "Starblossom",
        "A celestial flower possessing powerful restorative energy.",
        Rarity::Rare,
        60,
        3,
        30
    );

    mIngredients.emplace_back(
        9,
        "Dragonscale",
        "A resilient plant with scale-like leaves containing elemental energy.",
        Rarity::Rare,
        75,
        5,
        45
    );
}


// ========================================
// GET INGREDIENT BY ID
// ========================================

const Ingredient* GameData::GetIngredient(int id) const
{
    for (const Ingredient& ingredient : mIngredients)
    {
        if (ingredient.GetId() == id)
        {
            return &ingredient;
        }
    }

    return nullptr;
}


// ========================================
// GET ALL INGREDIENTS
// ========================================

const std::vector<Ingredient>& GameData::GetIngredients() const
{
    return mIngredients;
}


// ========================================
// GET INGREDIENT COUNT
// ========================================

int GameData::GetIngredientCount() const
{
    return static_cast<int>(mIngredients.size());
}