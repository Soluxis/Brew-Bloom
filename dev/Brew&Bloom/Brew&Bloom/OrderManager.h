#pragma once

#include "Customer.h"
#include "Potion.h"
#include "DemandForecast.h"

#include <random>
#include <string>
#include <vector>

class Inventory;
class GameData;

// Store sale details before the bottle is removed from inventory.
// Quality and patience are needed by the satisfaction system later.
struct OrderSaleResult
{
    int customerId = 0;
    int potionId = 0;
    int bottleId = 0;
    int quality = 0;
    int remainingPatience = 0;
    int totalPatience = 0;
    int goldEarned = 0;
};

// Events produced by one game-clock update.
struct OrderUpdateResult
{
    int arrivals = 0;
    std::vector<int> expiredCustomerIds;
    std::vector<int> endOfDayCustomerIds;
};

class OrderManager
{
private:
    friend class SaveManager;

    std::vector<Customer> mCustomers;
    int mNextCustomerId;
    int mNextArrivalTime;
    std::mt19937 mRandom;
    DemandForecast mTodayForecast;
    DemandForecast mTomorrowForecast;

    // ========================================
    // CUSTOMER GENERATION
    // ========================================
    const Potion* SelectRequestedPotion(
        const std::vector<Potion>& potions, int shopLevel);
    std::string GenerateCustomerName();
    int GeneratePatience(PotionRarity rarity);
    int GenerateArrivalInterval(int shopLevel);

    Customer* FindCustomer(int customerId);

    void ExpireWaitingCustomers(int currentTime, OrderUpdateResult& result);
    void CloseRemainingOrders(OrderUpdateResult& result);

public:
    OrderManager();

    // ========================================
    // CUSTOMER ARRIVALS
    // ========================================
    static int GetCapacity(int shopLevel);
    static int GetRarityWeight(PotionRarity rarity, int shopLevel);

    void PrepareForecasts(int day, const std::vector<Potion>& potions);
    const DemandForecast& GetTodayForecast() const;
    const DemandForecast& GetTomorrowForecast() const;

    OrderUpdateResult UpdateOrders(int currentTime, int openingTime,
        int closingTime, int endTime, int shopLevel,
        const std::vector<Potion>& potions);

    // ========================================
    // CUSTOMER MANAGEMENT
    // ========================================
    int AddCustomer(const std::string& name,
        const Potion& potion, int arrivalTime, int patience);

    const Customer* GetCustomer(int customerId) const;
    const std::vector<Customer>& GetCustomers() const;
    int GetActiveOrderCount() const;

    static constexpr int URGENT_PATIENCE_MINUTES = 10;
    int GetUrgentOrderCount(int currentTime) const;

    // ========================================
    // ORDER MANAGEMENT
    // ========================================
    bool CanFulfillOrder(int customerId, int currentTime,
        const Inventory& inventory) const;

    bool FulfillOrder(int customerId, int bottleId, int currentTime,
        const GameData& gameData, Inventory& inventory,
        OrderSaleResult& result);

    bool MarkServed(int customerId, int currentTime);
    bool MarkDeparted(int customerId);

    void BeginDay();
    void Reset();
};
