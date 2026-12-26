#include <memory>
#include <vector>
#include <utility>
#include <string>

#include "BrokerageSystem.h"

std::shared_ptr<BrokerageSystem> BrokerageSystem::getInstance() {
    static std::shared_ptr<BrokerageSystem> brokerageSystem(new BrokerageSystem());
    return brokerageSystem;
}

void BrokerageSystem::addListener(std::shared_ptr<Observer> observer, const std::string& symbol) {
    observerList.push_back({std::move(observer), symbol});
}

void BrokerageSystem::removeListener(std::shared_ptr<Observer> observer, const std::string& symbol) {
    for (size_t i = 0; i < this->observerList.size(); ) {
        const auto& currListener = this->observerList[i].first;

        if (!observer.owner_before(currListener) && !currListener.owner_before(observer) && symbol == this->observerList[i].second) {
            this->observerList.erase(this->observerList.begin() + i);
            continue;
        }

        i++;
    }
}

void BrokerageSystem::notifyListeners(const std::string& symbol, const int newPrice) {
    for (size_t i = 0; i < this->observerList.size(); i++) {
        if (this->observerList[i].second == symbol) {
            this->observerList[i].first->priceUpdate(symbol, newPrice);
        }
    }
}


void BrokerageSystem::movePrice(const std::string& symbol, const int newPrice) {

}

void BrokerageSystem::addNewStock(const std::string& symbol, const int startingPrice) {

}

int BrokerageSystem::getPrice(const std::string& symbol) {
    return -1;
}

