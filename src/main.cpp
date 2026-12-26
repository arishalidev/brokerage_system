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

class Account {

};

class OrderManager {

};




int main() {
    std::shared_ptr<BrokerageSystem> brokerageSystem = BrokerageSystem::getInstance();

    return 0;
}