#pragma once
#include "GameData.h"
#include "Inventory.h"
#include "Garden.h"
#include "Menu.h"
#include "GridMenu.h"
#include "BrewingStation.h"
#include "OrderManager.h"
#include "ReputationManager.h"
#include "SeedSupplier.h"
#include "DailyReport.h"
#include "UpgradeManager.h"
#include <string>
class ShopRenderer
{
private:
    std::string FormatTime(int totalMinutes) const;
    std::string CenterText(const std::string& text, int width) const;
    std::string CreateProgressBar(int progress, int maximum, int width) const;
public:
    void ClearScreen() const;
    void ShowMessage(const std::string& message) const;
    void ShowMenu(const Menu& menu) const;
    void ShowMainMenu() const;
    void ShowHowToPlay() const;
    void ShowShopHeader(int day, int currentTime, const ReputationManager& reputation, int gold) const;
    void ShowStationNavigation() const;
    void ShowOrderNotifications(const OrderManager& orders,
        const OrderUpdateResult& recentUpdate, int currentTime,
        bool showWaitingCount, int departureReputation) const;
    void ShowExitConfirmation() const;
    void ShowDailyReport(const DaySummary& summary) const;
    void ShowUpgradeDetails(const UpgradeDefinition* upgrade,
        const UpgradeManager& upgrades, int shopLevel, int gold,
        bool canSpendTime) const;
    void ShowUpgradeReceipt(const UpgradeDefinition& upgrade,
        const UpgradePurchaseResult& result) const;
    void ShowDemandForecast(const DemandForecast& forecast,
        const GameData& gameData, const Inventory& inventory,
        int shopLevel, bool tomorrow) const;
    void ShowCounter(int currentTime, int openingTime, int closingTime,
        int endTime, int shopLevel, const OrderManager& orders,
        const GameData& gameData, const Inventory& inventory) const;
    void ShowOrderDetails(const Customer& customer, const GameData& gameData,
        const Inventory& inventory, int currentTime) const;
    void ShowSaleRewards(const SaleRewards& rewards) const;
    void ShowSaleResult(const OrderSaleResult& sale, const SaleRewards& rewards,
        int actualReputation, const OrderManager& orders,
        const GameData& gameData, int serviceTime) const;
    void ShowLevelUp(int oldLevel, int newLevel) const;
    void ShowSupplierInfo() const;
    void ShowSupplierDetails(const Ingredient& ingredient,
        const Inventory& inventory, int shopLevel, int gold) const;
    void ShowSeedPurchasePreview(const Ingredient& ingredient,
        int quantity, int gold) const;
    void ShowSeedPurchaseResult(const Ingredient& ingredient,
        const SeedPurchaseResult& result, const Inventory& inventory) const;
    void ShowGarden(const Garden& garden, const GameData& gameData, const GridMenu* selection = nullptr) const;
    void ShowBrewing(const BrewingStation& brewing, const GameData& gameData) const;
    void ShowBrewResult(const Potion& potion, const BrewingResult& result, int instanceId) const;
    void ShowRecipe(const Potion& potion, const GameData& gameData, const Inventory& inventory) const;
    void ShowStorage(const GameData& gameData, const Inventory& inventory) const;
    void ShowIngredientSelection(const GameData& gameData) const;
    void ShowIngredientDetails(const Ingredient& ingredient, const Inventory& inventory) const;
    void ShowPlotSelection(const Garden& garden, const GameData& gameData) const;
    void ShowSeedSelection(const GameData& gameData, const Inventory& inventory, int plotId) const;
    void ShowHarvestSelection(const Garden& garden, const GameData& gameData) const;
};
