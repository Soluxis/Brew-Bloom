#include "DemandForecast.h"
#include <algorithm>
#include <array>

void DemandForecast::Generate(int day, const std::vector<Potion>& potions,
    std::mt19937& random)
{
    mDay = day;
    mFeaturedPotionIds.clear();

    const std::array<PotionRarity, 4> rarities =
    {
        PotionRarity::Common, PotionRarity::Uncommon,
        PotionRarity::Rare, PotionRarity::Legendary
    };

    for (PotionRarity rarity : rarities)
    {
        std::vector<int> candidates;
        for (const Potion& potion : potions)
        {
            if (potion.GetRarity() == rarity && potion.GetId() > 0)
            {
                candidates.push_back(potion.GetId());
            }
        }

        // A single recipe already has all demand within its tier.
        if (candidates.size() < 2) { continue; }

        std::uniform_int_distribution<std::size_t> pick(
            0, candidates.size() - 1);
        mFeaturedPotionIds.push_back(candidates[pick(random)]);
    }
}

int DemandForecast::GetDay() const
{
    return mDay;
}

const std::vector<int>& DemandForecast::GetFeaturedPotionIds() const
{
    return mFeaturedPotionIds;
}

bool DemandForecast::IsFeatured(int potionId) const
{
    return std::find(mFeaturedPotionIds.begin(), mFeaturedPotionIds.end(),
        potionId) != mFeaturedPotionIds.end();
}

int DemandForecast::GetRequestWeight(int potionId) const
{
    return IsFeatured(potionId) ? FEATURED_WEIGHT : NORMAL_WEIGHT;
}

int DemandForecast::GetRarityShare(const Potion& potion,
    const std::vector<Potion>& potions) const
{
    int totalWeight = 0;
    bool exists = false;

    for (const Potion& candidate : potions)
    {
        if (candidate.GetRarity() == potion.GetRarity() &&
            candidate.GetId() > 0)
        {
            totalWeight += GetRequestWeight(candidate.GetId());
            if (candidate.GetId() == potion.GetId()) { exists = true; }
        }
    }

    if (!exists || totalWeight == 0) { return 0; }
    return GetRequestWeight(potion.GetId()) * 100 / totalWeight;
}
