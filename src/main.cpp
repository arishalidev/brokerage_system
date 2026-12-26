/*
BrokerageSystem
- register user w/ starting balance and stocks
- add ticker
- move price
- followPrice(user)

OrderManager
- createOrder(market|limit)
- cancel order
- list of all orders
- list of open orders[map]


Account
- hold cash
- has an amount of shares 

User

Order
- id
- status
- OderType: tryfill()


Observer: user, order
Subject: BrokerageSystem
*/

#include <memory>
#include <vector>
#include <utility>
#include <string>
#include <iostream>
#include "Observer.h"
#include "BrokerageSystem.h"

class User {

};

class Account : public Observer {
    void priceUpdate() override {
        std::cout << "price!" << std::endl;
    }
};

class OrderManager {

};




int main() {
    std::shared_ptr<BrokerageSystem> brokerageSystem = BrokerageSystem::getInstance();

    std::shared_ptr<Account> a = std::make_shared<Account>();
    brokerageSystem->addListener(a, "AA");
    brokerageSystem->notifyListeners("AA");
    brokerageSystem->notifyListeners("AB");


    return 0;
}