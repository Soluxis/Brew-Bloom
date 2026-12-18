#include "DailyReport.h"

// ========================================
// REPORT CALCULATIONS
// ========================================

long long DaySummary::GetRevenue() const
{
    return salesGold + tipsGold;
}

long long DaySummary::GetNetGold() const
{
    return static_cast<long long>(closingGold) - openingGold;
}

int DaySummary::GetReputationChange() const
{
    return closingReputation - openingReputation;
}

int DaySummary::GetAverageQuality() const
{
    if (customersServed == 0) { return 0; }
    return totalPotionQuality / customersServed;
}

int DaySummary::GetServiceRate() const
{
    if (customersArrived == 0) { return 0; }
    return customersServed * 100 / customersArrived;
}

// ========================================
// START A FRESH DAY
// ========================================

void DailyReport::BeginDay(int day, int gold, int reputation, int level)
{
    mSummary = DaySummary{};
    mSummary.day = day;
    mSummary.openingGold = gold;
    mSummary.closingGold = gold;
    mSummary.openingReputation = reputation;
    mSummary.closingReputation = reputation;
    mSummary.openingLevel = level;
    mSummary.closingLevel = level;
    mClosed = false;
}

// ========================================
// RECORD DAILY ACTIVITY
// ========================================

void DailyReport::RecordSale(const OrderSaleResult& sale,
    const SaleRewards& rewards)
{
    if (mClosed || !rewards.valid) { return; }

    ++mSummary.customersServed;
    mSummary.salesGold += rewards.basePrice;
    mSummary.tipsGold += rewards.tipGold;
    mSummary.totalPotionQuality += sale.quality;
}

void DailyReport::RecordPurchase(const SeedPurchaseResult& purchase)
{
    if (mClosed || purchase.quantity <= 0) { return; }

    mSummary.seedExpenses += purchase.totalCost;
    mSummary.seedsPurchased += purchase.quantity;
}

void DailyReport::RecordUpgradePurchase(const UpgradePurchaseResult& purchase)
{
    if (mClosed || purchase.id == UpgradeId::None || purchase.totalCost <= 0)
        return;

    mSummary.upgradeExpenses += purchase.totalCost;
    ++mSummary.upgradesPurchased;
}

void DailyReport::RecordOrderUpdate(const OrderUpdateResult& update)
{
    if (mClosed) { return; }

    mSummary.customersArrived += update.arrivals;
    mSummary.customersExpired +=
        static_cast<int>(update.expiredCustomerIds.size());
    mSummary.customersLeftAtClosing +=
        static_cast<int>(update.endOfDayCustomerIds.size());
}

// ========================================
// CLOSE AND FREEZE THE REPORT
// ========================================

void DailyReport::CloseDay(int gold, int reputation, int level)
{
    if (mClosed) { return; }

    mSummary.closingGold = gold;
    mSummary.closingReputation = reputation;
    mSummary.closingLevel = level;
    mClosed = true;
}

const DaySummary& DailyReport::GetSummary() const
{
    return mSummary;
}
