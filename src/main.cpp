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

    return 0;
}