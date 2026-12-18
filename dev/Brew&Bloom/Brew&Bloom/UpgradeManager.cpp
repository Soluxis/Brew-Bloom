#include "UpgradeManager.h"

// ========================================
// UPGRADE DEFINITIONS
// ========================================
const std::vector<UpgradeDefinition>& UpgradeManager::GetDefinitions()
{
    static const std::vector<UpgradeDefinition> definitions =
    {
        {UpgradeId::CommonPreparation, "Common Herb Grinder",
            "Automates common ingredient preparation.", 60, 1},
        {UpgradeId::UncommonPreparation, "Enchanted Grinder",
            "Automates uncommon ingredient preparation.", 120, 2},
        {UpgradeId::RarePreparation, "Runic Grinder",
            "Automates rare ingredient preparation.", 220, 3},
        {UpgradeId::CommonTiming, "Common Auto-Stirrer",
            "Automates both timing QTEs for common potions.", 90, 1},
        {UpgradeId::UncommonTiming, "Enchanted Auto-Stirrer",
            "Automates both timing QTEs for uncommon potions.", 180, 2},
        {UpgradeId::RareTiming, "Runic Auto-Stirrer",
            "Automates both timing QTEs for rare potions.", 300, 3},
        {UpgradeId::LegendaryTiming, "Arcane Auto-Stirrer",
            "Automates both timing QTEs for legendary potions.", 450, 4}
    };

    return definitions;
}

const UpgradeDefinition* UpgradeManager::GetDefinition(UpgradeId id)
{
    for (const UpgradeDefinition& upgrade : GetDefinitions())
    {
        if (upgrade.id == id) { return &upgrade; }
    }
    return nullptr;
}

// ========================================
// OWNERSHIP AND AUTOMATION
// ========================================
bool UpgradeManager::IsOwned(UpgradeId id) const
{
    for (const OwnedUpgrade& upgrade : mOwnedUpgrades)
    {
        if (upgrade.id == id) { return true; }
    }
    return false;
}

bool UpgradeManager::IsEnabled(UpgradeId id) const
{
    for (const OwnedUpgrade& upgrade : mOwnedUpgrades)
    {
        if (upgrade.id == id) { return upgrade.enabled; }
    }
    return false;
}

bool UpgradeManager::SetEnabled(UpgradeId id, bool enabled)
{
    for (OwnedUpgrade& upgrade : mOwnedUpgrades)
    {
        if (upgrade.id == id)
        {
            upgrade.enabled = enabled;
            return true;
        }
    }
    return false;
}

const std::vector<OwnedUpgrade>& UpgradeManager::GetOwnedUpgrades() const
{
    return mOwnedUpgrades;
}

// ========================================
// PURCHASE TRANSACTION
// ========================================
bool UpgradeManager::CanPurchase(UpgradeId id, int shopLevel, int gold) const
{
    const UpgradeDefinition* upgrade = GetDefinition(id);
    return upgrade != nullptr && !IsOwned(id) &&
        shopLevel >= upgrade->requiredLevel &&
        gold >= upgrade->price;
}

bool UpgradeManager::Purchase(UpgradeId id, int shopLevel, int& gold,
    UpgradePurchaseResult& result)
{
    result = UpgradePurchaseResult{};
    if (!CanPurchase(id, shopLevel, gold)) { return false; }

    const UpgradeDefinition* upgrade = GetDefinition(id);
    mOwnedUpgrades.push_back({ id, true });
    gold -= upgrade->price;

    result.id = id;
    result.totalCost = upgrade->price;
    result.goldRemaining = gold;
    return true;
}

// ========================================
// QTE SCORE LOOKUP
// ========================================
int UpgradeManager::GetPreparationScore(Rarity rarity) const
{
    UpgradeId id = UpgradeId::None;
    switch (rarity)
    {
    case Rarity::Common: id = UpgradeId::CommonPreparation; break;
    case Rarity::Uncommon: id = UpgradeId::UncommonPreparation; break;
    case Rarity::Rare: id = UpgradeId::RarePreparation; break;
    default: return MANUAL_SCORE;
    }

    return IsEnabled(id) ? AUTOMATED_SCORE : MANUAL_SCORE;
}

int UpgradeManager::GetTimingScore(PotionRarity rarity) const
{
    UpgradeId id = UpgradeId::None;
    switch (rarity)
    {
    case PotionRarity::Common: id = UpgradeId::CommonTiming; break;
    case PotionRarity::Uncommon: id = UpgradeId::UncommonTiming; break;
    case PotionRarity::Rare: id = UpgradeId::RareTiming; break;
    case PotionRarity::Legendary: id = UpgradeId::LegendaryTiming; break;
    default: return MANUAL_SCORE;
    }

    return IsEnabled(id) ? AUTOMATED_SCORE : MANUAL_SCORE;
}

void UpgradeManager::Reset()
{
    mOwnedUpgrades.clear();
}
