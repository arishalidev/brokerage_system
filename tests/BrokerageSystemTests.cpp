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
}


TEST_F(ObserverTest, RemoveObserversNoSymbol) {
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o1_, "B");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 2);
    EXPECT_EQ(o1_->updates[1].second, 13);
}

TEST_F(ObserverTest, RemoveObserversNoObserver) {
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o2_, "A");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 2);
    EXPECT_EQ(o1_->updates[1].second, 13);
}


class StockMarketSystemTest : public testing::Test {
protected:
  void SetUp() override {
    bs_ = std::make_shared<BrokerageSystemTest>();
  }
  
  void TearDown() override {}

    std::shared_ptr<BrokerageSystemTest> bs_;
};

TEST_F(StockMarketSystemTest, AddsAndGetsPrice) {
    bs_->addNewStock("A", 1);
    EXPECT_EQ(bs_->getPrice("A"), 1);
}

TEST_F(StockMarketSystemTest, ThrowsOnNonExistingStock) {
    EXPECT_THROW(bs_->getPrice("A"), std::invalid_argument);
}

TEST_F(StockMarketSystemTest, ThrowsOnAddInvalidPrice) {
    EXPECT_THROW(bs_->addNewStock("A", 0), std::invalid_argument);
    EXPECT_THROW(bs_->addNewStock("A", -1), std::invalid_argument);
}

TEST_F(StockMarketSystemTest, ThrowsOnDuplicateAddition) {
    bs_->addNewStock("A", 1);
    EXPECT_THROW(bs_->addNewStock("A", 2), std::logic_error);
    EXPECT_EQ(bs_->getPrice("A"), 1);
}

TEST_F(StockMarketSystemTest, MovePrice) {
    bs_->addNewStock("A", 1);
    bs_->movePrice("A", 2);
    EXPECT_EQ(bs_->getPrice("A"), 2);
}

TEST_F(StockMarketSystemTest, ThrowsOnInvalidPriceMove) {
    bs_->addNewStock("A", 1);
    EXPECT_THROW(bs_->movePrice("A", 0), std::invalid_argument);
    EXPECT_THROW(bs_->movePrice("A", -1), std::invalid_argument);
    EXPECT_EQ(bs_->getPrice("A"), 1);
}

TEST_F(StockMarketSystemTest, ThrowsOnInvalidSymbolMove) {
    EXPECT_THROW(bs_->movePrice("A", 2), std::invalid_argument);
}

TEST_F(StockMarketSystemTest, MultipleSymbols) {
    bs_->addNewStock("A", 1);
    bs_->addNewStock("B", 2);

    bs_->movePrice("A", 2);
    EXPECT_EQ(bs_->getPrice("B"), 2);

    EXPECT_ANY_THROW(bs_->movePrice("A", -2));
    EXPECT_EQ(bs_->getPrice("B"), 2);

    EXPECT_ANY_THROW(bs_->addNewStock("B", -2));
    EXPECT_EQ(bs_->getPrice("B"), 2);
    EXPECT_EQ(bs_->getPrice("A"), 2);
}


class StockMarketSystemNotificationTest : public testing::Test {
protected:
  void SetUp() override {
    bs_ = std::make_shared<BrokerageSystemTest>();
    o_ = std::make_shared<ObserverStud>();

    bs_->addNewStock("A", 1);
    bs_->addNewStock("B", 2);

    bs_->addListener(o_, "A");

  }
  
  void TearDown() override {}
  
  std::shared_ptr<BrokerageSystemTest> bs_;
  std::shared_ptr<ObserverStud> o_;

};

TEST_F(StockMarketSystemNotificationTest, NotifiesListners) {

    bs_->movePrice("A", 5);
    bs_->movePrice("B", 5);

    EXPECT_EQ(o_->updates.size(), 1);
    EXPECT_EQ(o_->updates[0].first, "A");
    EXPECT_EQ(o_->updates[0].second, 5);
}


TEST_F(StockMarketSystemNotificationTest, DoesNotNotifyOnSamePriceMove) {
    bs_->movePrice("A", 1);
    EXPECT_EQ(o_->updates.size(), 0);
}

TEST_F(StockMarketSystemNotificationTest, DoesNotNotifyOnInvalid) {
    EXPECT_ANY_THROW(bs_->movePrice("A", 0));
    EXPECT_EQ(o_->updates.size(), 0);
}