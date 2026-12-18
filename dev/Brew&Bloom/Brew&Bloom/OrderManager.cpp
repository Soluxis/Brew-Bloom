#include "OrderManager.h"
#include "Inventory.h"
#include "GameData.h"

#include <array>
#include <cstddef>

// ========================================
// CUSTOMER GENERATION SETTINGS
// ========================================
namespace
{
    struct ShopLevelSettings
    {
        int capacity;
        int minArrivalInterval;
        int maxArrivalInterval;
        std::array<int, 4> rarityWeights;
    };

    // Weights: Common, Uncommon, Rare, Legendary.
    const ShopLevelSettings LEVEL_SETTINGS[] =
    {
        {2, 45, 60, {100, 0, 0, 0}},
        {3, 35, 50, {70, 30, 0, 0}},
        {3, 30, 45, {50, 35, 15, 0}},
        {4, 25, 40, {40, 35, 20, 5}},
        {5, 20, 35, {30, 35, 25, 10}}
    };

    const ShopLevelSettings& GetLevelSettings(int shopLevel)
    {
        if (shopLevel < 1) { shopLevel = 1; }
        if (shopLevel > 5) { shopLevel = 5; }

        return LEVEL_SETTINGS[shopLevel - 1];
    }

    int GetRarityIndex(PotionRarity rarity)
    {
        switch (rarity)
        {
        case PotionRarity::Common: return 0;
        case PotionRarity::Uncommon: return 1;
        case PotionRarity::Rare: return 2;
        case PotionRarity::Legendary: return 3;
        default: return -1;
        }
    }
}

// ========================================
// CONSTRUCTOR
// ========================================
OrderManager::OrderManager()
    : mNextCustomerId(1), mNextArrivalTime(-1),
    mRandom(std::random_device{}())
{
}

// ========================================
// CUSTOMER CAPACITY
// ========================================
int OrderManager::GetCapacity(int shopLevel)
{
    return GetLevelSettings(shopLevel).capacity;
}

// ========================================
// DAILY DEMAND FORECASTS
// ========================================
int OrderManager::GetRarityWeight(PotionRarity rarity, int shopLevel)
{
    int index = GetRarityIndex(rarity);
    return index >= 0 ? GetLevelSettings(shopLevel).rarityWeights[index] : 0;
}

void OrderManager::PrepareForecasts(int day, const std::vector<Potion>& potions)
{
    if (day <= 0 || mTodayForecast.GetDay() == day) { return; }

    if (mTomorrowForecast.GetDay() == day)
    {
        // Keep the exact forecast that the player saw yesterday.
        mTodayForecast = mTomorrowForecast;
    }
    else
    {
        mTodayForecast.Generate(day, potions, mRandom);
    }

    mTomorrowForecast.Generate(day + 1, potions, mRandom);
}

const DemandForecast& OrderManager::GetTodayForecast() const
{
    return mTodayForecast;
}

const DemandForecast& OrderManager::GetTomorrowForecast() const
{
    return mTomorrowForecast;
}

// ========================================
// GENERATE CUSTOMER NAME
// ========================================
std::string OrderManager::GenerateCustomerName()
{
    const std::array<std::string, 16> names =
    {
        "Mira", "Rowan", "Jasper", "Ivy",
        "Sylvie", "Bram", "Elara", "Finn",
        "Willow", "Alden", "Hazel", "Cora",
        "Felix", "Rune", "Sage", "Linden"
    };

    std::uniform_int_distribution<std::size_t> pick(0, names.size() - 1);
    return names[pick(mRandom)];
}

// ========================================
// GENERATE CUSTOMER PATIENCE
// ========================================
int OrderManager::GeneratePatience(PotionRarity rarity)
{
    int minimum = 30;
    int maximum = 40;

    switch (rarity)
    {
    case PotionRarity::Uncommon: minimum = 40; maximum = 60; break;
    case PotionRarity::Rare: minimum = 60; maximum = 80; break;
    case PotionRarity::Legendary: minimum = 75; maximum = 105; break;
    default: break;
    }

    std::uniform_int_distribution<int> pick(minimum, maximum);
    return pick(mRandom);
}

// ========================================
// GENERATE ARRIVAL INTERVAL
// ========================================
int OrderManager::GenerateArrivalInterval(int shopLevel)
{
    const ShopLevelSettings& settings = GetLevelSettings(shopLevel);

    std::uniform_int_distribution<int> pick(
        settings.minArrivalInterval,
        settings.maxArrivalInterval);

    return pick(mRandom);
}

// ========================================
// SELECT REQUESTED POTION
// ========================================
const Potion* OrderManager::SelectRequestedPotion(
    const std::vector<Potion>& potions, int shopLevel)
{
    std::array<std::vector<const Potion*>, 4> candidates;

    // Group definitions by rarity, not by their IDs.
    for (const Potion& potion : potions)
    {
        int index = GetRarityIndex(potion.GetRarity());
        if (index >= 0 && potion.GetId() > 0)
        {
            candidates[index].push_back(&potion);
        }
    }

    std::array<int, 4> weights = GetLevelSettings(shopLevel).rarityWeights;
    int totalWeight = 0;

    for (std::size_t i = 0; i < weights.size(); ++i)
    {
        // A missing rarity must never be selected.
        if (candidates[i].empty())
        {
            weights[i] = 0;
        }
        totalWeight += weights[i];
    }

    if (totalWeight == 0)
    {
        return nullptr;
    }

    // Choose the rarity first so adding recipes never changes tier odds.
    std::discrete_distribution<int> chooseRarity(
        weights.begin(), weights.end());

    const auto& matchingPotions = candidates[chooseRarity(mRandom)];

    // Forecasts change the recipe weights, not the rarity weights.
    std::vector<int> recipeWeights;
    for (const Potion* potion : matchingPotions)
    {
        recipeWeights.push_back(mTodayForecast.GetRequestWeight(potion->GetId()));
    }

    std::discrete_distribution<std::size_t> choosePotion(
        recipeWeights.begin(), recipeWeights.end());

    return matchingPotions[choosePotion(mRandom)];
}

// ========================================
// EXPIRE CUSTOMER PATIENCE
// ========================================
void OrderManager::ExpireWaitingCustomers(
    int currentTime, OrderUpdateResult& result)
{
    for (Customer& customer : mCustomers)
    {
        if (customer.IsWaiting() &&
            customer.GetRemainingPatience(currentTime) == 0)
        {
            if (customer.MarkDeparted())
            {
                result.expiredCustomerIds.push_back(customer.GetId());
            }
        }
    }
}

// ========================================
// END OF DAY
// ========================================
void OrderManager::CloseRemainingOrders(OrderUpdateResult& result)
{
    for (Customer& customer : mCustomers)
    {
        if (customer.MarkDeparted())
        {
            result.endOfDayCustomerIds.push_back(customer.GetId());
        }
    }
}

// ========================================
// UPDATE ARRIVALS AND PATIENCE
// ========================================
OrderUpdateResult OrderManager::UpdateOrders(
    int currentTime, int openingTime, int closingTime, int endTime,
    int shopLevel, const std::vector<Potion>& potions)
{
    OrderUpdateResult result;

    if (openingTime < 0 || currentTime < openingTime ||
        closingTime <= openingTime || endTime < closingTime)
    {
        return result;
    }

    // Do not simulate beyond the end of the workday.
    int updateTime = currentTime > endTime ? endTime : currentTime;

    if (mNextArrivalTime == -1)
    {
        mNextArrivalTime = openingTime;
    }

    // Process scheduled arrivals in chronological order.
    while (mNextArrivalTime <= updateTime &&
        mNextArrivalTime < closingTime)
    {
        int arrivalTime = mNextArrivalTime;
        mNextArrivalTime += GenerateArrivalInterval(shopLevel);

        // A customer expiring at this minute frees their spot
        // before the new arrival checks capacity.
        ExpireWaitingCustomers(arrivalTime, result);

        if (GetActiveOrderCount() >= GetCapacity(shopLevel))
        {
            continue;
        }

        const Potion* potion = SelectRequestedPotion(potions, shopLevel);

        if (potion != nullptr)
        {
            if (AddCustomer(GenerateCustomerName(), *potion,
                arrivalTime, GeneratePatience(potion->GetRarity())) != -1)
            {
                ++result.arrivals;
            }
        }
    }

    // Expire any remaining orders at the final clock time.
    ExpireWaitingCustomers(updateTime, result);

    // Existing customers may wait through closing preparation.
    // At the end of the workday, remaining orders are closed.
    if (updateTime >= endTime)
    {
        CloseRemainingOrders(result);
    }

    return result;
}

// ========================================
// ADD CUSTOMER
// ========================================
int OrderManager::AddCustomer(const std::string& name,
    const Potion& potion, int arrivalTime, int patience)
{
    if (name.empty() || potion.GetId() <= 0 ||
        arrivalTime < 0 || patience <= 0)
    {
        return -1;
    }

    int customerId = mNextCustomerId;

    mCustomers.emplace_back(customerId, name,
        potion.GetId(), arrivalTime, patience);

    ++mNextCustomerId;
    return customerId;
}

// ========================================
// FIND CUSTOMER - INTERNAL
// ========================================
Customer* OrderManager::FindCustomer(int customerId)
{
    for (Customer& customer : mCustomers)
    {
        if (customer.GetId() == customerId)
        {
            return &customer;
        }
    }

    return nullptr;
}

// ========================================
// GET CUSTOMER
// ========================================
const Customer* OrderManager::GetCustomer(int customerId) const
{
    for (const Customer& customer : mCustomers)
    {
        if (customer.GetId() == customerId)
        {
            return &customer;
        }
    }

    return nullptr;
}

const std::vector<Customer>& OrderManager::GetCustomers() const
{
    return mCustomers;
}

// ========================================
// ACTIVE ORDER COUNT
// ========================================
int OrderManager::GetActiveOrderCount() const
{
    int count = 0;

    for (const Customer& customer : mCustomers)
    {
        if (customer.IsWaiting())
        {
            ++count;
        }
    }

    return count;
}

// ========================================
// URGENT ORDER COUNT
// ========================================
int OrderManager::GetUrgentOrderCount(int currentTime) const
{
    int count = 0;

    for (const Customer& customer : mCustomers)
    {
        if (customer.IsWaiting() && currentTime >= customer.GetArrivalTime())
        {
            int remaining = customer.GetRemainingPatience(currentTime);

            if (remaining > 0 && remaining <= URGENT_PATIENCE_MINUTES)
            {
                ++count;
            }
        }
    }

    return count;
}

// ========================================
// CHECK ORDER FULFILLMENT
// ========================================
bool OrderManager::CanFulfillOrder(int customerId, int currentTime,
    const Inventory& inventory) const
{
    const Customer* customer = GetCustomer(customerId);

    return customer != nullptr && customer->IsWaiting() &&
        currentTime >= customer->GetArrivalTime() &&
        customer->GetRemainingPatience(currentTime) > 0 &&
        inventory.GetPotionQuantity(customer->GetPotionId()) > 0;
}

// ========================================
// FULFILL ORDER
// ========================================
bool OrderManager::FulfillOrder(int customerId, int bottleId,
    int currentTime, const GameData& gameData, Inventory& inventory,
    OrderSaleResult& result)
{
    result = OrderSaleResult{};

    if (!CanFulfillOrder(customerId, currentTime, inventory))
    {
        return false;
    }

    Customer* customer = FindCustomer(customerId);
    const PotionInstance* bottle = inventory.GetPotionInstance(bottleId);

    if (bottle == nullptr || bottle->potionId != customer->GetPotionId())
    {
        return false;
    }

    const Potion* potion = gameData.GetPotion(customer->GetPotionId());
    if (potion == nullptr || potion->GetBasePrice() < 0)
    {
        return false;
    }

    // Copy the receipt data before mutating either collection.
    OrderSaleResult sale;
    sale.customerId = customerId;
    sale.potionId = potion->GetId();
    sale.bottleId = bottleId;
    sale.quality = bottle->quality;
    sale.remainingPatience = customer->GetRemainingPatience(currentTime);
    sale.totalPatience = customer->GetPatience();
    sale.goldEarned = potion->GetBasePrice();

    // All validation is complete. The same single-threaded inventory
    // contains this exact bottle, and the customer is still waiting.
    if (!inventory.RemovePotion(bottleId))
    {
        return false;
    }

    // CanFulfillOrder checked the same conditions as MarkServed;
    // removing an inventory bottle does not modify the customer.
    customer->MarkServed(currentTime);

    result = sale;
    return true;
}

// ========================================
// UPDATE ORDER STATUS
// ========================================
bool OrderManager::MarkServed(int customerId, int currentTime)
{
    Customer* customer = FindCustomer(customerId);
    return customer != nullptr && customer->MarkServed(currentTime);
}

bool OrderManager::MarkDeparted(int customerId)
{
    Customer* customer = FindCustomer(customerId);
    return customer != nullptr && customer->MarkDeparted();
}

// ========================================
// RESET
// ========================================
void OrderManager::BeginDay()
{
    mCustomers.clear();
    mNextArrivalTime = -1;
}

void OrderManager::Reset()
{
    mNextCustomerId = 1;
    mTodayForecast = DemandForecast{};
    mTomorrowForecast = DemandForecast{};
    BeginDay();
}
