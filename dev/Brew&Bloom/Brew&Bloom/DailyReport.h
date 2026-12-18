#pragma once

#include "OrderManager.h"
#include "ReputationManager.h"
#include "SeedSupplier.h"
#include "UpgradeManager.h"

// A snapshot of one workday. Financial totals use long long so
// multiple transactions can be added without overflowing an int.
struct DaySummary
{
    int day = 1;
    int openingGold = 0;
    int closingGold = 0;
    int openingReputation = 0;
    int closingReputation = 0;
    int openingLevel = 1;
    int closingLevel = 1;

    long long salesGold = 0;
    long long tipsGold = 0;
    long long seedExpenses = 0;
    int seedsPurchased = 0;
    long long upgradeExpenses = 0;
    int upgradesPurchased = 0;

    int customersArrived = 0;
    int customersServed = 0;
    int customersExpired = 0;
    int customersLeftAtClosing = 0;
    int totalPotionQuality = 0;

    long long GetRevenue() const;
    long long GetNetGold() const;
    int GetReputationChange() const;
    int GetAverageQuality() const;
    int GetServiceRate() const;
};

class DailyReport
{
private:
    friend class SaveManager;

    DaySummary mSummary;
    bool mClosed = true;

public:
    void BeginDay(int day, int gold, int reputation, int level);

    // Record completed transactions and actual customer events.
    void RecordSale(const OrderSaleResult& sale, const SaleRewards& rewards);
    void RecordPurchase(const SeedPurchaseResult& purchase);
    void RecordUpgradePurchase(const UpgradePurchaseResult& purchase);
    void RecordOrderUpdate(const OrderUpdateResult& update);

    void CloseDay(int gold, int reputation, int level);
    const DaySummary& GetSummary() const;
};
