#pragma once

#include "Customer.h"
#include "Potion.h"

#include <string>
#include <vector>

class OrderManager
{
private:
    std::vector<Customer> mCustomers;
    int mNextCustomerId;

    Customer* FindCustomer(int customerId);

public:
    OrderManager();

    // ========================================
    // CUSTOMER MANAGEMENT
    // ========================================
    int AddCustomer(const std::string& name,
        const Potion& potion, int arrivalTime, int patience);

    const Customer* GetCustomer(int customerId) const;
    const std::vector<Customer>& GetCustomers() const;
    int GetActiveOrderCount() const;

    // ========================================
    // ORDER MANAGEMENT
    // ========================================
    bool MarkServed(int customerId, int currentTime);
    bool MarkDeparted(int customerId);

    void Reset();
};
