#include "BrokerageSystem.h"
#include "User.h"

#include <memory>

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