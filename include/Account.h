#pragma once

#include "Observer.h"
#include "Order.h"

#include <vector>
#include <utility>
#include <unordered_map>
#include <string>

class Account : public Observer {
public:
    Account(const int startingBalance = 0, const std::vector<std::pair<std::string, int>>& startingShares = {});
    void priceUpdate(const std::string& symbol, const int price) override;
    void addOrder(std::unique_ptr<Order> order);

// Protected for testing
protected:
    std::unordered_map<std::string, int> shares;
    std::unordered_map<std::string, std::shared_ptr<Order>> orderMap;
    int balance;
};