#pragma once

#include "Observer.h"
#include "Account.h"
#include "Order.h"
#include "User.h"
#include "OrderUpdate.h"

#include <memory>
#include <vector>
#include <utility>
#include <string>
#include <unordered_map>
#include <functional>
#include <queue>
#include <climits>

#define MAX_RECURSION 20

struct QueueInformation {
    std::string symbol;
    int priceAtCall;
    std::shared_ptr<Observer> observer;
};

class Subject {
public:
    virtual void addListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId = INT_MIN) = 0;
    virtual void removeListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId = INT_MIN) = 0;
    virtual void notifyListeners(const std::string& symbol, const int newPrice) = 0;
    virtual ~Subject() = default;
};


class BrokerageSystem : Subject, OrderUpdate {
public:
    static std::shared_ptr<BrokerageSystem> getInstance();

    void addListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId = INT_MIN) override;
    void removeListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId = INT_MIN) override;
    void notifyListeners(const std::string& symbol, const int newPrice) override;
    
    void createOrder(std::shared_ptr<User> user, std::unique_ptr<Order> order);

    void movePrice(const std::string& symbol, const int newPrice);
    void addNewStock(const std::string& symbol, const int startingPrice);
    int getPrice(const std::string& symbol);

    void orderUpdate(std::shared_ptr<Account> observer, const Status newStatus, const std::string& symbol, const int orderId) override;

    void registerUser(std::shared_ptr<User>, const int startingBalance = 0, const std::vector<std::pair<std::string, int>>& startingShares = {});
    BrokerageSystem(const BrokerageSystem&) = delete;

// protected for testing
protected:
    BrokerageSystem() {}
    std::queue<QueueInformation> queueOfNotifications;
    std::vector<std::pair<std::shared_ptr<User>, std::shared_ptr<Account>>> userAccountList;
    int callSize = 0;
    std::vector<std::pair<std::shared_ptr<Observer>, std::string>> observerList;
    std::unordered_map<std::string, int> stockMarket;

};
