#pragma once
#include <string>
#include <vector>

// Potion tiers are separate from ingredient rarities.
enum class PotionRarity { Common, Uncommon, Rare, Legendary };

struct RecipeIngredient
{
    int ingredientId;
    int quantity;
};

class Potion
{
private:
    int mId;
    std::string mName;
    std::string mDescription;
    PotionRarity mRarity;
    std::vector<RecipeIngredient> mRecipe;
    int mBrewingTime;
    int mIdealTemperature;
    int mTemperatureTolerance;
    int mBasePrice;
public:
    Potion(int id, const std::string& name,
        const std::string& description, PotionRarity rarity,
        const std::vector<RecipeIngredient>& recipe,
        int brewingTime, int idealTemperature,
        int temperatureTolerance, int basePrice);
    int GetId() const;
    const std::string& GetName() const;
    const std::string& GetDescription() const;
    PotionRarity GetRarity() const;
    std::string GetRarityName() const;
    const std::vector<RecipeIngredient>& GetRecipe() const;
    int GetBrewingTime() const;
    int GetIdealTemperature() const;
    int GetTemperatureTolerance() const;
    int GetBasePrice() const;
};
