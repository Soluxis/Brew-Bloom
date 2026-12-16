#pragma once

#include <string>

enum class OrderStatus
{
    Waiting,
    Served,
    Departed
};

// Each customer requests one potion.
class Customer
{
private:
    int mId;
    std::string mName;
    int mPotionId;

    // All times are measured in in-game minutes.
    int mArrivalTime;
    int mPatience;
    OrderStatus mStatus;

public:
    Customer(int id, const std::string& name,
        int potionId, int arrivalTime, int patience);

    // ========================================
    // GETTERS
    // ========================================
    int GetId() const;
    const std::string& GetName() const;
    int GetPotionId() const;
    int GetArrivalTime() const;
    int GetPatience() const;
    int GetRemainingPatience(int currentTime) const;
    OrderStatus GetStatus() const;
    bool IsWaiting() const;

    // ========================================
    // ORDER STATE
    // ========================================
    bool MarkServed(int currentTime);
    bool MarkDeparted();
};
