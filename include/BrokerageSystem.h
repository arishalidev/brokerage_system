#pragma once

#include "Observer.h"
#include <memory>
#include <vector>
#include <utility>
#include <string>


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

    BrokerageSystem(const BrokerageSystem&) = delete;

private:
    std::vector<std::pair<std::shared_ptr<Observer>, std::string>> observerList;

// Singleton protected for testing
protected:
    BrokerageSystem() {}
};
