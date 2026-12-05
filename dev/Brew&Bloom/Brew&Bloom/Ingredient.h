#pragma once

#include <string>

enum class Rarity
{
    Common,
    Uncommon,
    Rare
};

class Ingredient
{
private:
    int mId;
    std::string mName;
    std::string mDescription;

    Rarity mRarity;

    int mGrowthTime;
    int mHarvestYield;
    int mSeedCost;

public:
    Ingredient(int id,
        const std::string& name,
        const std::string& description,
        Rarity rarity,
        int growthTime,
        int harvestYield,
        int seedCost);

    // Getters
    int GetId() const;
    const std::string& GetName() const;
    const std::string& GetDescription() const;

    Rarity GetRarity() const;
    std::string GetRarityName() const;

    int GetGrowthTime() const;
    int GetHarvestYield() const;
    int GetSeedCost() const;
};