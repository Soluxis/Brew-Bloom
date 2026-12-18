#pragma once

#include "Ingredient.h"
#include "Potion.h"

#include <string>
#include <vector>

enum class UpgradeId
{
    None = 0,
    CommonPreparation = 1,
    UncommonPreparation = 2,
    RarePreparation = 3,
    CommonTiming = 4,
    UncommonTiming = 5,
    RareTiming = 6,
    LegendaryTiming = 7
};

struct UpgradeDefinition
{
    UpgradeId id;
    std::string name;
    std::string description;
    int price;
    int requiredLevel;
};

struct OwnedUpgrade
{
    UpgradeId id;
    bool enabled;
};

struct UpgradePurchaseResult
{
    UpgradeId id = UpgradeId::None;
    int totalCost = 0;
    int goldRemaining = 0;
};

class UpgradeManager
{
private:
    friend class SaveManager;

    std::vector<OwnedUpgrade> mOwnedUpgrades;

public:
    static constexpr int AUTOMATED_SCORE = 90;
    static constexpr int MANUAL_SCORE = -1;
    static constexpr int PURCHASE_TIME = 5;

    static const std::vector<UpgradeDefinition>& GetDefinitions();
    static const UpgradeDefinition* GetDefinition(UpgradeId id);

    bool IsOwned(UpgradeId id) const;
    bool IsEnabled(UpgradeId id) const;
    bool SetEnabled(UpgradeId id, bool enabled);
    const std::vector<OwnedUpgrade>& GetOwnedUpgrades() const;

    bool CanPurchase(UpgradeId id, int shopLevel, int gold) const;
    bool Purchase(UpgradeId id, int shopLevel, int& gold,
        UpgradePurchaseResult& result);

    // -1 means manual QTE; otherwise use the fixed automation score.
    int GetPreparationScore(Rarity rarity) const;
    int GetTimingScore(PotionRarity rarity) const;

    void Reset();
};
