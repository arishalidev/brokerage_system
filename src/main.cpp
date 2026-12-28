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

#include "BrokerageSystem.h"
#include "User.h"

int main() {
    std::shared_ptr<BrokerageSystem> brokerageSystem = BrokerageSystem::getInstance();

    brokerageSystem->addNewStock("AAPL", 150);
    brokerageSystem->addNewStock("GOOG", 2800);

    std::shared_ptr<User> Alice = std::make_shared<User>("Alice");
    brokerageSystem->registerUser(Alice, 20000);
    brokerageSystem->addListener(Alice, "AAPL");
    brokerageSystem->addListener(Alice, "GOOG");

    std::shared_ptr<User> Bob = std::make_shared<User>("Bob");
    brokerageSystem->registerUser(Bob, 25000, {{"AAPL", 50}});
    brokerageSystem->addListener(Bob, "AAPL");

    brokerageSystem->movePrice("AAPL", 2);

    return 0;
}