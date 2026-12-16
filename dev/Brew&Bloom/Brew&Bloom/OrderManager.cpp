#include "OrderManager.h"

// ========================================
// CONSTRUCTOR
// ========================================
OrderManager::OrderManager()
    : mNextCustomerId(1)
{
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
void OrderManager::Reset()
{
    mCustomers.clear();
    mNextCustomerId = 1;
}
