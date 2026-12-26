#include <gtest/gtest.h>
#include <stdexcept>
#include <memory>
#include <string>
#include <vector>
#include <utility>

#include "BrokerageSystem.h"
#include "Observer.h"

// Remove singleton for test
class BrokerageSystemTest : public BrokerageSystem {
public:
    TestableLogger() {}
}

class ObserverStud : public Observer {
    void priceUpdate(const std::string& symbol, const int price) override {
        updates.push_back({symbol, price});
    }

    std::vector<std::pair<std::string, int>> updates;
};

class ObserverTest : public testing::Test {
protected:
  void SetUp() override {
    bs_ = make_shared<BrokerageSystemTest>();
    o1_ = make_shared<ObserverStud>();
  }
  
  void TearDown() override {}

  std::shared_ptr<BrokerageSystemTest> bs_;
  std::shared_ptr<BrokerageSystemTest> o1_;
};

TEST_F(ObserverTest, AddsObservers) {
    
}