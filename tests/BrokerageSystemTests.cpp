#include <gtest/gtest.h>
#include <stdexcept>
#include "BrokerageSystem.h"
#include "Observer.h"

class ObserverStud : public Observer {
    void priceUpdate() override {
        std::cout << "newPrice!" << std::endl;
    }
};

