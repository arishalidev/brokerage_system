#include <gtest/gtest.h>
#include <stdexcept>
#include <memory>
#include <string>
#include <vector>
#include <utility>

#include "BrokerageSystem.h"
#include "Observer.h"
#include "User.h"
#include "Order.h"

// Remove singleton for test
class BrokerageSystemTest : public BrokerageSystem {
public:
    BrokerageSystemTest() {}
    int getQueueSize() const {
        return this->queueOfNotifications.size();
    }

    int getCallSize() const {
        return this->callSize;
    }

    size_t getRegisterListSize() {
        return userAccountList.size();
    }

    size_t getSubscribedCount() {
        return observerList.size();
    }

    std::shared_ptr<Account> getAccountFromUser(const std::shared_ptr<User> user) {
        for (size_t i = 0; i < userAccountList.size(); i++) {
            if (!userAccountList[i].first.owner_before(user) && !user.owner_before(userAccountList[i].first)) {
                return userAccountList[i].second;
            }
        } 

        return nullptr;
    }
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

    bs_->addNewStock("A", 12);
    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    EXPECT_EQ(o1_->updates.size(), 1);
    EXPECT_EQ(o1_->updates[0].first, "A");
    EXPECT_EQ(o1_->updates[0].second, 12);
}

TEST_F(ObserverTest, AddRejectsInvalid) {
    EXPECT_THROW(bs_->addListener(o1_, "A"), std::logic_error);

    bs_->addNewStock("A", 12);
    EXPECT_THROW(bs_->addListener(o1_, "A", -4), std::invalid_argument);
    bs_->addListener(o1_, "A");

    EXPECT_THROW(bs_->addListener(o1_, "A"), std::logic_error);
    EXPECT_THROW(bs_->addListener(o2_, "B"), std::logic_error);
}

TEST_F(ObserverTest, AddOrderListener) {
    bs_->addNewStock("A", 12);
    bs_->addListener(o1_, "A", 1);
    bs_->addListener(o1_, "A", 2);
    bs_->addListener(o1_, "A");

    EXPECT_THROW(bs_->addListener(o1_, "A", 1), std::logic_error);
    EXPECT_THROW(bs_->addListener(o1_, "A", 2), std::logic_error);
    EXPECT_THROW(bs_->addListener(o1_, "A"), std::logic_error);

    bs_->addNewStock("B", 12);
    bs_->addListener(o1_, "B");
    bs_->addListener(o1_, "B", 1);

    bs_->movePrice("B", 13);
    EXPECT_EQ(o1_->updates.size(), 2);

    bs_->movePrice("A", 13);
    bs_->movePrice("A", 14);
    EXPECT_EQ(o1_->updates.size(), 8);
}

TEST_F(ObserverTest, RemoveOrderListener) {
    bs_->addNewStock("A", 12);
    bs_->addListener(o1_, "A", 1);

    bs_->addNewStock("B", 12);
    bs_->addListener(o1_, "B", 1);

    bs_->movePrice("B", 13);
    bs_->movePrice("A", 14);

    EXPECT_EQ(o1_->updates.size(), 2);

    bs_->removeListener(o1_, "A", 1);
    bs_->movePrice("A", 14);
    
    EXPECT_EQ(o1_->updates.size(), 2);
     
    bs_->movePrice("B", 14);
    EXPECT_EQ(o1_->updates.size(), 3);
}

TEST_F(ObserverTest, AddAndNotifyMultipleObservers) {

    bs_->addNewStock("A", 12);
    bs_->addNewStock("B", 12);

    bs_->addListener(o1_, "A");
    bs_->addListener(o2_, "B");
    bs_->movePrice("A", 13);

    EXPECT_EQ(o2_->updates.size(), 0);

    bs_->movePrice("B", 13);
    bs_->movePrice("B", 14);

    EXPECT_EQ(o2_->updates.size(), 2);
    EXPECT_EQ(o1_->updates.size(), 1);
}


TEST_F(ObserverTest, RemoveObservers) {
    bs_->addNewStock("A", 12);

    bs_->addListener(o1_, "A");
    bs_->notifyListeners("A", 12);

    bs_->removeListener(o1_, "A");
    bs_->notifyListeners("A", 13);

    EXPECT_EQ(o1_->updates.size(), 1);
    EXPECT_EQ(o1_->updates[0].first, "A");
}


TEST_F(ObserverTest, RemoveThrowsOnInvalid) {
    bs_->addNewStock("A", 12);

    bs_->addListener(o1_, "A");
    bs_->movePrice("A", 13);

    EXPECT_THROW(bs_->removeListener(o1_, "B"), std::logic_error);
    EXPECT_THROW(bs_->removeListener(o1_, "A", 5), std::logic_error);
    EXPECT_THROW(bs_->removeListener(o1_, "A", -5), std::invalid_argument);
    bs_->movePrice("A", 14);

    EXPECT_EQ(o1_->updates.size(), 2);
}

TEST_F(ObserverTest, RemoveThrowsOnNoListener) {
    bs_->addNewStock("A", 12);
    EXPECT_THROW(bs_->removeListener(o1_, "A"), std::logic_error);
}

TEST_F(ObserverTest, NotifyRejectsInvalid) {
    EXPECT_THROW(bs_->notifyListeners("A", 1), std::logic_error);
    bs_->addNewStock("A", 12);
    bs_->notifyListeners("A", 1);
    EXPECT_THROW(bs_->notifyListeners("B", 1), std::logic_error);
}

// Reentrancy tests
class RecursiveNotifications : public Observer {
public:
    RecursiveNotifications(std::shared_ptr<BrokerageSystemTest> bs) : bs_(std::move(bs)) {}
    
    void priceUpdate(const std::string& symbol, const int price) override {
        if (price < MAX_RECURSION + 10) {
            callsMade++;
            bs_->movePrice(symbol, price + 1);
        }
    }

    inline static int callsMade = 0;
private:
    std::shared_ptr<BrokerageSystemTest> bs_;
};

TEST(ReentrancyTest, ValidateRecursiveNotifications) {
  std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
  std::shared_ptr<RecursiveNotifications> o_ = std::make_shared<RecursiveNotifications>(bs_);
  
  bs_->addNewStock("A", 5);
  bs_->addListener(o_, "A");
  
  bs_->movePrice("A", MAX_RECURSION - 5);
  EXPECT_EQ(o_->callsMade, MAX_RECURSION - 5);

  EXPECT_EQ(bs_->getQueueSize(), 0);
  EXPECT_EQ(bs_->getCallSize(), 0);

  
  EXPECT_THROW(bs_->movePrice("A", 5), std::overflow_error);
}

class StalePrice : public Observer {
public:
    StalePrice(std::shared_ptr<BrokerageSystemTest> bs) : bs_(std::move(bs)) {}
    
    void priceUpdate(const std::string& symbol, const int price) override {

        updatesSeen++;

        if (price < 20) {
            bs_->movePrice(symbol, price + 20);
        }
    }

    inline static int updatesSeen = 0;
private:
    std::shared_ptr<BrokerageSystemTest> bs_;
};

TEST(ReentrancyTest, StalePriceGetsIgnored) {
  std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
  std::shared_ptr<StalePrice> o1_ = std::make_shared<StalePrice>(bs_);
  std::shared_ptr<StalePrice> o2_ = std::make_shared<StalePrice>(bs_);

  bs_->addNewStock("A", 10);
  bs_->addListener(o1_, "A");
  bs_->addListener(o2_, "A");

  bs_->notifyListeners("A", 10);

  EXPECT_EQ(bs_->getQueueSize(), 0);
  EXPECT_EQ(bs_->getCallSize(), 0);

  EXPECT_EQ(o1_->updatesSeen, 3);
}

class ThrowInUpdate : public Observer {
public:
    ThrowInUpdate(std::shared_ptr<BrokerageSystemTest> bs, int id) : bs_(std::move(bs)), id_(id) {}
    
    void priceUpdate(const std::string& symbol, const int price) override {
        if (this->id_ == 2) {
            throw std::runtime_error("Test");
        }
        this->seen = true;
    }

    bool seen = false;

private:
    std::shared_ptr<BrokerageSystemTest> bs_;
    int id_;
};

TEST(ReentrancyTest, AllListnersNotifiedInThrow) {
  std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
  std::shared_ptr<ThrowInUpdate> o1_ = std::make_shared<ThrowInUpdate>(bs_, 1);
  std::shared_ptr<ThrowInUpdate> o2_ = std::make_shared<ThrowInUpdate>(bs_, 2);
  std::shared_ptr<ThrowInUpdate> o3_ = std::make_shared<ThrowInUpdate>(bs_, 3);

  bs_->addNewStock("A", 10);
  bs_->addListener(o1_, "A");
  bs_->addListener(o2_, "A");
  bs_->addListener(o3_, "A");

  bs_->movePrice("A", 15);

  EXPECT_EQ(bs_->getQueueSize(), 0);
  EXPECT_EQ(bs_->getCallSize(), 0);

  EXPECT_EQ(o1_->seen, true);
  EXPECT_EQ(o2_->seen, false);
  EXPECT_EQ(o3_->seen, true);
}

class Unsubscribe : public Observer {
public:
    Unsubscribe(std::shared_ptr<BrokerageSystemTest> bs, int id) : bs_(std::move(bs)), id_(id) {}
    
    void priceUpdate(const std::string& symbol, const int price) override {

        if (this->id_ == 2) {
            this->bs_->removeListener(o_, symbol);
        }

        if (this->id_ == 3 && updates == 0) {
            this->bs_->removeListener(fo_, symbol);
        }

        if (this->id_ == 3 && updates == 1) {
            this->bs_->removeListener(o_, symbol);
        }

        if (this->id_ == 4 && updates == 0) {
            this->bs_->movePrice(symbol, price + 1);
            this->bs_->removeListener(o_, symbol);
        }

        updates++;
    }

    int updates = 0;
    std::shared_ptr<Unsubscribe> o_;
    std::shared_ptr<Unsubscribe> fo_;

private:
    std::shared_ptr<BrokerageSystemTest> bs_;
    int id_;
};

TEST(ReentrancyTest, UnsubscribeLogic) {
  std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
  std::shared_ptr<Unsubscribe> o1_ = std::make_shared<Unsubscribe>(bs_, 1);

  std::shared_ptr<Unsubscribe> o2_ = std::make_shared<Unsubscribe>(bs_, 2);
  o2_->o_ = o2_;

  std::shared_ptr<Unsubscribe> o3_ = std::make_shared<Unsubscribe>(bs_, 3);
  o3_->o_ = o3_;

  std::shared_ptr<Unsubscribe> o4_ = std::make_shared<Unsubscribe>(bs_, 4);
  o4_->o_ = o4_;

  std::shared_ptr<Unsubscribe> o5_ = std::make_shared<Unsubscribe>(bs_, 5);
  o3_->fo_ = o5_;



  bs_->addNewStock("A", 10);
  bs_->addListener(o1_, "A");
  bs_->addListener(o2_, "A");
  bs_->addListener(o3_, "A");
  bs_->addListener(o4_, "A");
  bs_->addListener(o5_, "A");

  bs_->movePrice("A", 15);
  
  EXPECT_EQ(o1_->updates, 2);
  EXPECT_EQ(o2_->updates, 1);
  EXPECT_EQ(o3_->updates, 2);
  EXPECT_EQ(o4_->updates, 1);
  EXPECT_EQ(o5_->updates, 0);

  EXPECT_EQ(bs_->getQueueSize(), 0);
  EXPECT_EQ(bs_->getCallSize(), 0);
}


class Subscribe : public Observer {
public:
    Subscribe(std::shared_ptr<BrokerageSystemTest> bs, int id) : bs_(std::move(bs)), id_(id) {}
    
    void priceUpdate(const std::string& symbol, const int price) override {

        if (this->id_ == 1 && updates == 0) {
            this->bs_->addListener(o_, symbol);
        }

        if (this->id_ == 2 && updates == 0) {
            this->bs_->movePrice(symbol, price + 1);
        }

        this->updates++;
    }

    int updates = 0;
    std::shared_ptr<Subscribe> o_;

private:
    std::shared_ptr<BrokerageSystemTest> bs_;
    int id_;
};

TEST(ReentrancyTest, SubscribeLogic) {
  std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
  std::shared_ptr<Subscribe> o1_ = std::make_shared<Subscribe>(bs_, 1);
  std::shared_ptr<Subscribe> o2_ = std::make_shared<Subscribe>(bs_, 2);
  std::shared_ptr<Subscribe> o3_ = std::make_shared<Subscribe>(bs_, 3);
  o1_->o_ = o3_;

  bs_->addNewStock("A", 10);
  bs_->addListener(o1_, "A");
  bs_->addListener(o2_, "A");

  bs_->movePrice("A", 15);
  
  EXPECT_EQ(o1_->updates, 2);
  EXPECT_EQ(o2_->updates, 2);
  EXPECT_EQ(o3_->updates, 1);

  EXPECT_EQ(bs_->getQueueSize(), 0);
  EXPECT_EQ(bs_->getCallSize(), 0);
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

TEST_F(StockMarketSystemTest, ThrowsOnAddWithSeperator) {
    EXPECT_THROW(bs_->addNewStock("A|", 1), std::invalid_argument);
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

TEST(RegisterUser, DuplicateRegistration) {
    std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
    std::shared_ptr<User> user = std::make_shared<User>("User");

    bs_->registerUser(user);
    EXPECT_THROW(bs_->registerUser(user), std::logic_error);
    EXPECT_EQ(bs_->getRegisterListSize(), 1);

}

TEST(RegisterUser, RegistersMultipleUsers) {
    std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
    std::shared_ptr<User> user = std::make_shared<User>("User");
    std::shared_ptr<User> user2 = std::make_shared<User>("User");

    bs_->registerUser(user);
    bs_->registerUser(user2);
    
    EXPECT_EQ(bs_->getRegisterListSize(), 2);
}

TEST(RegisterUser, ValidatesStock) {
    std::shared_ptr<BrokerageSystemTest> bs_ = std::make_shared<BrokerageSystemTest>();
    std::shared_ptr<User> user = std::make_shared<User>("User");

    using ShareAndCount = std::vector<std::pair<std::string, int>>;

    EXPECT_THROW(bs_->registerUser(user, 0, ShareAndCount{{"A", 1}}), std::logic_error);
    bs_->addNewStock("A", 12);
    bs_->registerUser(user, 0, ShareAndCount{{"A", 1}});

    EXPECT_EQ(bs_->getRegisterListSize(), 1);
}

class BrokerageSystemOrderTest : public testing::Test {
protected:
  void SetUp() override {
    bs_ = std::make_shared<BrokerageSystemTest>();

    bs_->addNewStock("AAPL", 150);
    bs_->addNewStock("GOOG", 2800);

    user1 = std::make_shared<User>("u1");
    bs_->registerUser(user1, 20000);

    user2 = std::make_shared<User>("u2");
  }
  
  void TearDown() override {}
  
  std::shared_ptr<BrokerageSystemTest> bs_;
  std::shared_ptr<User> user1;
  std::shared_ptr<User> user2;
};
 
TEST_F(BrokerageSystemOrderTest, ThrowsOnInvalid) {

    std::unique_ptr<Order> buy1 = std::make_unique<LimitOrder>("AAPL", 1, true, 1);
    std::unique_ptr<Order> buy2 = std::make_unique<LimitOrder>("AMC", 1, true, 1);
    std::unique_ptr<Order> buy3 = std::make_unique<MarketOrder>("GOOG", 1, true, 1);

    bs_->createOrder(user1, std::move(buy1));
    EXPECT_THROW(bs_->createOrder(user1, std::move(buy2)), std::logic_error);
    bs_->createOrder(user1, std::move(buy3));

    buy1 = std::make_unique<LimitOrder>("AAPL", 1, true, 1);
    buy2 = std::make_unique<LimitOrder>("AMC", 1, true, 1);
    buy3 = std::make_unique<MarketOrder>("GOOG", 1, true, 1);

    EXPECT_THROW(bs_->createOrder(user2, std::move(buy1)), std::logic_error);
    EXPECT_THROW(bs_->createOrder(user2, std::move(buy2)), std::logic_error);
    EXPECT_THROW(bs_->createOrder(user2, std::move(buy3)), std::logic_error);

    buy1 = std::make_unique<LimitOrder>("AAPL", 9999, true, 1);
    std::unique_ptr<Order> sell1 = std::make_unique<LimitOrder>("AAPL", 150, false, 1);
    std::unique_ptr<Order> sell2 = std::make_unique<LimitOrder>("AAPL", 149, false, 1);

    EXPECT_THROW(bs_->createOrder(user1, std::move(buy1)), std::logic_error);
    bs_->createOrder(user1, std::move(sell1));
    EXPECT_THROW(bs_->createOrder(user1, std::move(sell2)), std::logic_error);

    EXPECT_EQ(bs_->getSubscribedCount(), 3);
}

TEST_F(BrokerageSystemOrderTest, OrderUpdate) {
    std::unique_ptr<Order> buy1 = std::make_unique<LimitOrder>("AAPL", 1, true, 1);
    std::unique_ptr<Order> buy2 = std::make_unique<LimitOrder>("AAPL", 1, true, 1);

    buy2->setOrderStatus(Status::FILLED);
    int orderId = buy2->getId();

    bs_->createOrder(user1, std::move(buy1));
    bs_->createOrder(user1, std::move(buy2));

    EXPECT_EQ(bs_->getSubscribedCount(), 2);


    bs_->orderUpdate(bs_->getAccountFromUser(user1), Status::FILLED, "AAPL", orderId);
    EXPECT_EQ(bs_->getSubscribedCount(), 1);
}
/*
Call updateOrder

check if filled or cancled
    remove observer 
*/
