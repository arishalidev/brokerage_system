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
    BrokerageSystemTest() {}
};

class ObserverStud : public Observer {
public:
    void priceUpdate(const std::string& symbol, const int price) override {
        updates.push_back({symbol, price});
    }

    std::vector<std::pair<std::string, int>> updates;
};

class ObserverTest : public testing::Test {
protected:
  void SetUp() override {
    bs_ = std::make_shared<BrokerageSystemTest>();
    o1_ = std::make_shared<ObserverStud>();
    o2_ = std::make_shared<ObserverStud>();
  }
  
  void TearDown() override {}

  std::shared_ptr<BrokerageSystemTest> bs_;
  std::shared_ptr<ObserverStud> o1_;
  std::shared_ptr<ObserverStud> o2_;
};

TEST_F(ObserverTest, AddsObservers) {
    EXPECT_EQ(o1_->updates.size(), 0);
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    EXPECT_EQ(o1_->updates.size(), 1);
    EXPECT_EQ(o1_->updates[0].first, "A");
    EXPECT_EQ(o1_->updates[0].second, 12);
}

TEST_F(ObserverTest, AddsMultipleObservers) {
    bs_->addListener(o1_, "A");
    bs_->addListener(o2_, "B");
    bs_->notifyListeners("A", 12);

    EXPECT_EQ(o2_->updates.size(), 0);

    bs_->notifyListeners("B", 13);
    bs_->notifyListeners("B", 14);

    EXPECT_EQ(o2_->updates.size(), 2);
    EXPECT_EQ(o1_->updates.size(), 1);
}


TEST_F(ObserverTest, RemoveObservers) {
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o1_, "A");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 1);
    EXPECT_EQ(o1_->updates[0].first, "A");
    EXPECT_EQ(o1_->updates[0].second, 12);
}


TEST_F(ObserverTest, RemoveObservers2) {
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o1_, "B");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 2);
    EXPECT_EQ(o1_->updates[1].first, "A");
    EXPECT_EQ(o1_->updates[1].second, 13);
}

TEST_F(ObserverTest, RemoveObservers3) {
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o2_, "A");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 2);
    EXPECT_EQ(o1_->updates[1].first, "A");
    EXPECT_EQ(o1_->updates[1].second, 13);
}
