#pragma once

#include "Potion.h"
#include <random>
#include <vector>

// One day's demand trends. Store recipe IDs rather than pointers.
class DemandForecast
{
private:
    friend class SaveManager;

    int mDay = 0;
    std::vector<int> mFeaturedPotionIds;

public:
    static constexpr int FEATURED_WEIGHT = 3;
    static constexpr int NORMAL_WEIGHT = 1;

    void Generate(int day, const std::vector<Potion>& potions,
        std::mt19937& random);

    int GetDay() const;
    const std::vector<int>& GetFeaturedPotionIds() const;
    bool IsFeatured(int potionId) const;
    int GetRequestWeight(int potionId) const;

    // Probability within the potion's rarity, not across all customers.
    int GetRarityShare(const Potion& potion,
        const std::vector<Potion>& potions) const;
};
