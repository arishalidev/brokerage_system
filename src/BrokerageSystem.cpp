#include <memory>
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>

#include "BrokerageSystem.h"

std::shared_ptr<BrokerageSystem> BrokerageSystem::getInstance() {
    static std::shared_ptr<BrokerageSystem> brokerageSystem(new BrokerageSystem());
    return brokerageSystem;
}

void BrokerageSystem::addListener(std::shared_ptr<Observer> observer, const std::string& symbol) {

    if (!this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol does not exist in stock market");
    }

    for (size_t i = 0; i < this->observerList.size(); i++) {
        const auto& currListener = this->observerList[i].first;

        if (!observer.owner_before(currListener) && !currListener.owner_before(observer) && symbol == this->observerList[i].second) {
            throw std::logic_error("Observer is already subscribed!");
        }
    }

    observerList.push_back({std::move(observer), symbol});
}

void BrokerageSystem::removeListener(std::shared_ptr<Observer> observer, const std::string& symbol) {

    if (!this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol does not exist in stock market");
    }

    for (size_t i = 0; i < this->observerList.size(); ) {
        const auto& currListener = this->observerList[i].first;

        if (!observer.owner_before(currListener) && !currListener.owner_before(observer) && symbol == this->observerList[i].second) {
            this->observerList.erase(this->observerList.begin() + i);
            return;
        }

        i++;
    }

    throw std::logic_error("Observer is not subscribed");

}

void BrokerageSystem::notifyListeners(const std::string& symbol, const int newPrice) {

    if (!this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol does not exist in stock market");
    }
    
    for (size_t i = 0; i < this->observerList.size(); i++) {
        if (this->observerList[i].second == symbol) {
            this->observerList[i].first->priceUpdate(symbol, newPrice);
        }
    }
}


void BrokerageSystem::movePrice(const std::string& symbol, const int newPrice) {
    if (!this->stockMarket.count(symbol)) {
        throw std::invalid_argument("Symbol not found");
    }

    if (newPrice <= 0) {
        throw std::invalid_argument("Stock price cannot be <= 0");
    }

    const int oldPrice = this->stockMarket.at(symbol);

    this->stockMarket[symbol] = newPrice;

    if (oldPrice != newPrice) {
        this->notifyListeners(symbol, newPrice);
    }


}

void BrokerageSystem::addNewStock(const std::string& symbol, const int startingPrice) {
    if (this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol already exists");
    }

    if (startingPrice <= 0) {
        throw std::invalid_argument("Stock price cannot be <= 0");
    }

    this->stockMarket[symbol] = startingPrice;

}

int BrokerageSystem::getPrice(const std::string& symbol) {
    if (!this->stockMarket.count(symbol)) {
        throw std::invalid_argument("Symbol not found");
    }

    return this->stockMarket.at(symbol);
}

