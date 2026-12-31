#include <memory>
#include <vector>
#include <utility>
#include <string>
#include <stdexcept>
#include <iostream>
#include <climits>

#include "BrokerageSystem.h"
#include "User.h"
#include "Account.h"

std::shared_ptr<BrokerageSystem> BrokerageSystem::getInstance() {
    static std::shared_ptr<BrokerageSystem> brokerageSystem(new BrokerageSystem());
    return brokerageSystem;
}

void BrokerageSystem::addListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId) {

    if (!this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol does not exist in stock market");
    }

    if (orderId != INT_MIN) {
        if (orderId < 0) {
            throw std::invalid_argument("Order id cannot be negative!");
        } else {
            symbol.append("|" + std::to_string(orderId));
        }
    }


    for (size_t i = 0; i < this->observerList.size(); i++) {
        const auto& currListener = this->observerList[i].first;

        if (!observer.owner_before(currListener) && !currListener.owner_before(observer) && symbol == this->observerList[i].second) {
            throw std::logic_error("Observer is already subscribed for this symbol!");
        }
    }

    observerList.push_back({std::move(observer), symbol});
}

void BrokerageSystem::removeListener(std::shared_ptr<Observer> observer, std::string symbol, const int orderId) {

    if (!this->stockMarket.count(symbol)) {
        throw std::logic_error("Symbol does not exist in stock market");
    }

    if (orderId != INT_MIN) {
        if (orderId < 0) {
            throw std::invalid_argument("Order id cannot be negative!");
        } else {
            symbol.append("|" + std::to_string(orderId));
        }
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
        const std::string observerSymbol = this->observerList[i].second.substr(0, this->observerList[i].second.find("|"));
        if (observerSymbol == symbol) {
            QueueInformation newQueueInfo{observerSymbol, newPrice, this->observerList[i].first};
            this->queueOfNotifications.push(newQueueInfo);
        }
    }

    this->callSize++;

    if (this->callSize == 1) {
        while (!this->queueOfNotifications.empty()) {
            QueueInformation queueInformation = this->queueOfNotifications.front();
            this->queueOfNotifications.pop();

            if (this->stockMarket[queueInformation.symbol] != queueInformation.priceAtCall) {
                continue;
            }
            
            bool listnerSubscribed = false;
            for (size_t i = 0; i < this->observerList.size(); i++) {
                const auto& currListener = this->observerList[i].first;
                const std::string observerSymbol = this->observerList[i].second.substr(0, this->observerList[i].second.find("|"));

                if (!queueInformation.observer.owner_before(currListener) && !currListener.owner_before(queueInformation.observer) && queueInformation.symbol == observerSymbol) {
                    listnerSubscribed = true;
                    break;
                }
            }

            try {
                if (listnerSubscribed) {
                    queueInformation.observer->priceUpdate(queueInformation.symbol, queueInformation.priceAtCall);
                }

            } catch (...) {
                std::cerr << "Error when notifying listner" << std::endl;
            }

            if (this->callSize >= MAX_RECURSION) {
                this->callSize = 0;
                while (!this->queueOfNotifications.empty()) { this->queueOfNotifications.pop(); }
                throw std::overflow_error("Recursivley called notifyListners too many times");
            }
        }

        this->callSize = 0;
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
 
    if (symbol.find("|") != std::string::npos) {
        throw std::invalid_argument("Stock symbol cannot contain  char '|'");
    }

    this->stockMarket[symbol] = startingPrice;

}

int BrokerageSystem::getPrice(const std::string& symbol) {
    if (!this->stockMarket.count(symbol)) {
        throw std::invalid_argument("Symbol not found");
    }

    return this->stockMarket.at(symbol);
}

void BrokerageSystem::registerUser(std::shared_ptr<User> newUser, const int startingBalance, const std::vector<std::pair<std::string, int>>& startingShares) {
    for (size_t i = 0; i < userAccountList.size(); i++) {
        if (!userAccountList[i].first.owner_before(newUser) && !newUser.owner_before(userAccountList[i].first)) {
            throw std::logic_error("User is already registered");
        }
    } 

    for (size_t i = 0; i < startingShares.size(); i++) {
        const std::string& stockSymbol = startingShares[i].first;
        if (!this->stockMarket.count(stockSymbol)) {
            throw std::logic_error("Invalid stock");
        }
    }

    userAccountList.push_back({std::move(newUser), std::make_shared<Account>(startingBalance, startingShares)});
}

void BrokerageSystem::createOrder(std::shared_ptr<User> user, std::unique_ptr<Order> order) {
    if (!stockMarket.count(order->getSymbol())) {
        throw std::logic_error("Symbol does not exist in stock market");
    }

    int registerIndex = INT_MIN;
    for (size_t i = 0; i < userAccountList.size(); i++) {
        if (!userAccountList[i].first.owner_before(user) && !user.owner_before(userAccountList[i].first)) {
            registerIndex = i;
            break;
        }
    } 
    
    if (registerIndex == INT_MIN) {
        throw std::logic_error("User does not have an account");
    }


    if (order->getBuy()) {
        if (stockMarket.at(order->getSymbol()) < order->getPrice()) {
            throw std::logic_error("Cannot set buy lower than current price");
        }
    } else {
        if (stockMarket.at(order->getSymbol()) > order->getPrice()) {
            throw std::logic_error("Cannot set sell higher than current price");
        }
    }

    auto& account = userAccountList[registerIndex].second;
    this->addListener(account, order->getSymbol(), order->getId());
}

void BrokerageSystem::orderUpdate(std::shared_ptr<Account> order, const Status newStatus, const std::string& symbol, const int orderId) {
    if (newStatus == Status::OPEN) {
        return;
    }

    removeListener(order, symbol, orderId);
}
