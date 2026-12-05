#include "Ingredient.h"

// ========================================
// CONSTRUCTOR
// ========================================

Ingredient::Ingredient(int id,
    const std::string& name,
    const std::string& description,
    Rarity rarity,
    int growthTime,
    int harvestYield,
    int seedCost)
    : mId(id),
    mName(name),
    mDescription(description),
    mRarity(rarity),
    mGrowthTime(growthTime),
    mHarvestYield(harvestYield),
    mSeedCost(seedCost)
{
}


// ========================================
// GETTERS
// ========================================

int Ingredient::GetId() const
{
    return mId;
}

const std::string& Ingredient::GetName() const
{
    return mName;
}

const std::string& Ingredient::GetDescription() const
{
    return mDescription;
}

Rarity Ingredient::GetRarity() const
{
    return mRarity;
}

int Ingredient::GetGrowthTime() const
{
    return mGrowthTime;
}

int Ingredient::GetHarvestYield() const
{
    return mHarvestYield;
}

int Ingredient::GetSeedCost() const
{
    return mSeedCost;
}


// ========================================
// RARITY NAME
// ========================================

std::string Ingredient::GetRarityName() const
{
    switch (mRarity)
    {
    case Rarity::Common:
        return "Common";

    case Rarity::Uncommon:
        return "Uncommon";

    case Rarity::Rare:
        return "Rare";

    default:
        return "Unknown";
    }
}