#include "ReputationManager.h"

#include <limits>

namespace
{
    const int LEVEL_THRESHOLDS[] = { 0, 50, 150, 350, 650 };
    const char* const LEVEL_NAMES[] =
    {
        "Humble Apothecary",
        "Local Favorite",
        "Established Alchemist",
        "Renowned Potion Shop",
        "Master Apothecary"
    };

    int ClampLevel(int level)
    {
        if (level < 1) { return 1; }
        if (level > ReputationManager::MAX_LEVEL)
        {
            return ReputationManager::MAX_LEVEL;
        }
        return level;
    }
}

ReputationManager::ReputationManager()
    : mReputation(0), mShopLevel(1)
{
}

// ========================================
// CUSTOMER SATISFACTION
// ========================================
SaleRewards ReputationManager::CalculateSaleRewards(
    int basePrice, int quality, int remainingPatience, int totalPatience)
{
    SaleRewards rewards;

    if (basePrice < 0 || quality < 0 || quality > 100 ||
        totalPatience <= 0 || remainingPatience <= 0 ||
        remainingPatience > totalPatience)
    {
        return rewards;
    }

    rewards.valid = true;
    rewards.basePrice = basePrice;
    rewards.patiencePercent = static_cast<int>(
        100LL * remainingPatience / totalPatience);

    // Patience determines the tip and the wait-time reputation.
    if (rewards.patiencePercent >= 75)
    {
        rewards.tipPercent = 30;
        rewards.patienceReputation = 3;
    }
    else if (rewards.patiencePercent >= 50)
    {
        rewards.tipPercent = 20;
        rewards.patienceReputation = 2;
    }
    else if (rewards.patiencePercent >= 25)
    {
        rewards.tipPercent = 10;
        rewards.patienceReputation = 1;
    }

    // Quality independently affects reputation.
    if (quality >= 90) { rewards.qualityReputation = 2; }
    else if (quality >= 75) { rewards.qualityReputation = 1; }
    else if (quality >= 50) { rewards.qualityReputation = 0; }
    else if (quality >= 25) { rewards.qualityReputation = -1; }
    else { rewards.qualityReputation = -2; }

    // Gold uses whole numbers; round fractional tips down.
    rewards.tipGold = static_cast<int>(
        static_cast<long long>(basePrice) * rewards.tipPercent / 100);
    rewards.totalGold = static_cast<long long>(basePrice) + rewards.tipGold;
    rewards.reputationChange = rewards.patienceReputation +
        rewards.qualityReputation;

    return rewards;
}

// ========================================
// SHOP PROGRESSION
// ========================================
int ReputationManager::GetReputation() const { return mReputation; }
int ReputationManager::GetShopLevel() const { return mShopLevel; }

int ReputationManager::GetLevelThreshold(int level)
{
    return LEVEL_THRESHOLDS[ClampLevel(level) - 1];
}

const char* ReputationManager::GetLevelName(int level)
{
    return LEVEL_NAMES[ClampLevel(level) - 1];
}

int ReputationManager::GetNextLevelThreshold() const
{
    if (mShopLevel >= MAX_LEVEL) { return -1; }
    return GetLevelThreshold(mShopLevel + 1);
}

void ReputationManager::UpdateShopLevel()
{
    // Only increase unlocked levels, even when reputation later drops.
    while (mShopLevel < MAX_LEVEL &&
        mReputation >= GetLevelThreshold(mShopLevel + 1))
    {
        ++mShopLevel;
    }
}

int ReputationManager::ApplyReputation(int amount)
{
    int previous = mReputation;
    long long next = static_cast<long long>(mReputation) + amount;

    if (next < 0) { next = 0; }
    if (next > (std::numeric_limits<int>::max)())
    {
        next = (std::numeric_limits<int>::max)();
    }

    mReputation = static_cast<int>(next);
    UpdateShopLevel();

    return mReputation - previous;
}

int ReputationManager::ApplyDeparturePenalties(std::size_t count)
{
    // Avoid multiplying an arbitrarily large count into an int.
    if (count > static_cast<std::size_t>(mReputation / DEPARTURE_PENALTY))
    {
        return ApplyReputation(-mReputation);
    }

    return ApplyReputation(
        -static_cast<int>(count) * DEPARTURE_PENALTY);
}

void ReputationManager::Reset()
{
    mReputation = 0;
    mShopLevel = 1;
}
