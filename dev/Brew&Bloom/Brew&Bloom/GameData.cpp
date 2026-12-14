#include "GameData.h"

GameData::GameData()
{
    InitializeIngredients();
    InitializePotions();
}

// ========================================
// INGREDIENT DEFINITIONS
// ========================================
void GameData::InitializeIngredients()
{
    mIngredients.emplace_back(1, "Bloodleaf", "A crimson medicinal herb with restorative properties.", Rarity::Common, 15, 2, 4);
    mIngredients.emplace_back(2, "Windroot", "A lightweight root infused with wind energy.", Rarity::Common, 20, 3, 6);
    mIngredients.emplace_back(3, "Sunpetal", "A golden flower that absorbs sunlight and purifies impurities.", Rarity::Common, 25, 5, 8);
    mIngredients.emplace_back(4, "Moonbloom", "A luminous blue flower rich in magical energy.", Rarity::Uncommon, 30, 3, 12);
    mIngredients.emplace_back(5, "Embercap", "A warm, fiery mushroom that enhances strength.", Rarity::Uncommon, 35, 2, 10);
    mIngredients.emplace_back(6, "Frostfern", "A crystalline cooling fern with defensive properties.", Rarity::Uncommon, 45, 4, 16);
    mIngredients.emplace_back(7, "Shadowmoss", "A dark moss that suppresses light and magical presence.", Rarity::Rare, 50, 2, 20);
    mIngredients.emplace_back(8, "Starblossom", "A celestial flower with powerful restorative properties.", Rarity::Rare, 60, 3, 30);
    mIngredients.emplace_back(9, "Dragonscale", "Scale-like leaves containing immense elemental energy.", Rarity::Rare, 75, 5, 45);
}

// ========================================
// POTION DEFINITIONS
// ========================================
void GameData::InitializePotions()
{
    mPotions.emplace_back(1, "Healing Potion", "Restores health.", PotionRarity::Common, std::vector<RecipeIngredient>{{1, 2}}, 10, 75, 10, 15);
    mPotions.emplace_back(2, "Swiftness Potion", "Enhances movement speed.", PotionRarity::Common, std::vector<RecipeIngredient>{{2, 2}}, 10, 60, 10, 15);
    mPotions.emplace_back(3, "Antidote", "Neutralizes poisons.", PotionRarity::Common, std::vector<RecipeIngredient>{{1, 1}, { 3, 2 }}, 10, 85, 10, 20);
    mPotions.emplace_back(4, "Mana Potion", "Restores magical energy.", PotionRarity::Uncommon, std::vector<RecipeIngredient>{{4, 2}}, 15, 65, 8, 25);
    mPotions.emplace_back(5, "Strength Potion", "Enhances physical strength.", PotionRarity::Uncommon, std::vector<RecipeIngredient>{{1, 1}, { 5, 1 }}, 15, 90, 8, 25);
    mPotions.emplace_back(6, "Resistance Potion", "Improves defensive resilience.", PotionRarity::Uncommon, std::vector<RecipeIngredient>{{6, 1}, { 3, 1 }}, 15, 50, 8, 25);
    mPotions.emplace_back(7, "Invisibility Potion", "Conceals the drinker from sight.", PotionRarity::Rare, std::vector<RecipeIngredient>{{7, 1}, { 2, 1 }}, 20, 55, 5, 40);
    mPotions.emplace_back(8, "Greater Healing Potion", "Provides powerful restoration.", PotionRarity::Rare, std::vector<RecipeIngredient>{{8, 1}, { 1, 2 }}, 20, 80, 5, 45);
    mPotions.emplace_back(9, "Invulnerability Potion", "Grants temporary protection from harm.", PotionRarity::Rare, std::vector<RecipeIngredient>{{9, 1}, { 6, 1 }, { 5, 1 }}, 20, 95, 5, 65);
    mPotions.emplace_back(10, "Elixir of Ascension", "Unleashes extraordinary magical power.", PotionRarity::Legendary, std::vector<RecipeIngredient>{{9, 1}, { 8, 1 }, { 7, 1 }}, 30, 100, 3, 100);
}

const Ingredient* GameData::GetIngredient(int id) const
{
    for (const Ingredient& ingredient : mIngredients)
    {
        if (ingredient.GetId() == id) return &ingredient;
    }
    return nullptr;
}
const std::vector<Ingredient>& GameData::GetIngredients() const { return mIngredients; }
int GameData::GetIngredientCount() const { return static_cast<int>(mIngredients.size()); }

const Potion* GameData::GetPotion(int id) const
{
    for (const Potion& potion : mPotions)
    {
        if (potion.GetId() == id) return &potion;
    }
    return nullptr;
}
const std::vector<Potion>& GameData::GetPotions() const { return mPotions; }
int GameData::GetPotionCount() const { return static_cast<int>(mPotions.size()); }
