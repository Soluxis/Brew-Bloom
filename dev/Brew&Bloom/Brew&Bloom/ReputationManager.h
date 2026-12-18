#pragma once

#include <cstddef>

// The calculation result can be previewed before committing a sale.
struct SaleRewards
{
    bool valid = false;
    int basePrice = 0;
    int tipPercent = 0;
    int tipGold = 0;
    long long totalGold = 0;
    int patiencePercent = 0;
    int patienceReputation = 0;
    int qualityReputation = 0;
    int reputationChange = 0;
};

class ReputationManager
{
private:
    friend class SaveManager;

    int mReputation;
    int mShopLevel;

    void UpdateShopLevel();

public:
    static constexpr int MAX_LEVEL = 5;
    static constexpr int DEPARTURE_PENALTY = 2;

    ReputationManager();

    // ========================================
    // SALE REWARDS
    // ========================================
    static SaleRewards CalculateSaleRewards(int basePrice, int quality,
        int remainingPatience, int totalPatience);

    // ========================================
    // SHOP PROGRESSION
    // ========================================
    int GetReputation() const;
    int GetShopLevel() const;
    int GetNextLevelThreshold() const;
    static int GetLevelThreshold(int level);
    static const char* GetLevelName(int level);

    // Returns the actual reputation change after clamping at zero.
    int ApplyReputation(int amount);
    int ApplyDeparturePenalties(std::size_t count);

    void Reset();
};
