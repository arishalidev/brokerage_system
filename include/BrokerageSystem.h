#pragma once

#include "Observer.h"
#include <memory>
#include <vector>
#include <utility>
#include <string>
#include <unordered_map>
#include <functional>
#include <queue>

#define MAX_RECURSION 20

struct QueueInformation {
    std::function<void(const std::string&, int)> updateFunction;
    std::string symbol;
    int priceAtCall;
    std::shared_ptr<Observer> observer;
};

class Subject {
public:
    virtual void addListener(std::shared_ptr<Observer> observer, const std::string& symbol) = 0;
    virtual void removeListener(std::shared_ptr<Observer> observer, const std::string& symbol) = 0;
    virtual void notifyListeners(const std::string& symbol, const int newPrice) = 0;
    virtual ~Subject() = default;
};


class BrokerageSystem : Subject {
public:
    static std::shared_ptr<BrokerageSystem> getInstance();

    void addListener(std::shared_ptr<Observer> observer, const std::string& symbol) override;
    void removeListener(std::shared_ptr<Observer> observer, const std::string& symbol) override;
    void notifyListeners(const std::string& symbol, const int newPrice) override;

    void movePrice(const std::string& symbol, const int newPrice);
    void addNewStock(const std::string& symbol, const int startingPrice);
    int getPrice(const std::string& symbol);

    BrokerageSystem(const BrokerageSystem&) = delete;

private:
    std::vector<std::pair<std::shared_ptr<Observer>, std::string>> observerList;
    std::unordered_map<std::string, int> stockMarket;

// Singleton protected for testing
protected:
    BrokerageSystem() {}
    std::queue<QueueInformation> queueOfNotifications;
    int callSize = 0;
};
