#include "Potion.h"

// ========================================
// CONSTRUCTOR
// ========================================
Potion::Potion(int id, const std::string& name,
    const std::string& description, PotionRarity rarity,
    const std::vector<RecipeIngredient>& recipe,
    int brewingTime, int idealTemperature,
    int temperatureTolerance, int basePrice)
    : mId(id), mName(name), mDescription(description),
    mRarity(rarity), mRecipe(recipe), mBrewingTime(brewingTime),
    mIdealTemperature(idealTemperature),
    mTemperatureTolerance(temperatureTolerance), mBasePrice(basePrice)
{
}

// ========================================
// GETTERS
// ========================================
int Potion::GetId() const { return mId; }
const std::string& Potion::GetName() const { return mName; }
const std::string& Potion::GetDescription() const { return mDescription; }
PotionRarity Potion::GetRarity() const { return mRarity; }
const std::vector<RecipeIngredient>& Potion::GetRecipe() const { return mRecipe; }
int Potion::GetBrewingTime() const { return mBrewingTime; }
int Potion::GetIdealTemperature() const { return mIdealTemperature; }
int Potion::GetTemperatureTolerance() const { return mTemperatureTolerance; }
int Potion::GetBasePrice() const { return mBasePrice; }

std::string Potion::GetRarityName() const
{
    switch (mRarity)
    {
    case PotionRarity::Common: return "Common";
    case PotionRarity::Uncommon: return "Uncommon";
    case PotionRarity::Rare: return "Rare";
    case PotionRarity::Legendary: return "Legendary";
    default: return "Unknown";
    }
}
