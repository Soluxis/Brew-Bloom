#include "Customer.h"

#include <algorithm>

// ========================================
// CONSTRUCTOR
// ========================================
Customer::Customer(int id, const std::string& name,
    int potionId, int arrivalTime, int patience)
    : mId(id), mName(name), mPotionId(potionId),
    mArrivalTime(arrivalTime), mPatience(patience),
    mStatus(OrderStatus::Waiting)
{
}

// ========================================
// GETTERS
// ========================================
int Customer::GetId() const { return mId; }
const std::string& Customer::GetName() const { return mName; }
int Customer::GetPotionId() const { return mPotionId; }
int Customer::GetArrivalTime() const { return mArrivalTime; }
int Customer::GetPatience() const { return mPatience; }
OrderStatus Customer::GetStatus() const { return mStatus; }

bool Customer::IsWaiting() const
{
    return mStatus == OrderStatus::Waiting;
}

// ========================================
// REMAINING PATIENCE
// ========================================
int Customer::GetRemainingPatience(int currentTime) const
{
    if (!IsWaiting())
    {
        return 0;
    }

    int elapsed = std::max(0, currentTime - mArrivalTime);
    return std::max(0, mPatience - elapsed);
}

// ========================================
// ORDER STATE
// ========================================
bool Customer::MarkServed(int currentTime)
{
    if (!IsWaiting() || currentTime < mArrivalTime ||
        GetRemainingPatience(currentTime) <= 0)
    {
        return false;
    }

    mStatus = OrderStatus::Served;
    return true;
}

bool Customer::MarkDeparted()
{
    if (!IsWaiting())
    {
        return false;
    }

    mStatus = OrderStatus::Departed;
    return true;
}
