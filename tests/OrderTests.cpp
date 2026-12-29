#include "Order.h"

#include <gtest/gtest.h>


//TODO Create paramatarized test
TEST(OrderConstructor, ThrowsOnInvalidInput) {
    EXPECT_THROW(LimitOrder("AAPL", 0, true, 1), std::invalid_argument);
    EXPECT_THROW(LimitOrder("AAPL", -1, true, 1), std::invalid_argument);
    EXPECT_THROW(LimitOrder("AAPL", 1, true, 0), std::invalid_argument);
    EXPECT_THROW(LimitOrder("AAPL", 1, true, -1), std::invalid_argument);

    EXPECT_THROW(MarketOrder("AAPL", 0, true, 1), std::invalid_argument);
    EXPECT_THROW(MarketOrder("AAPL", -1, true, 1), std::invalid_argument);
    EXPECT_THROW(MarketOrder("AAPL", 1, true, 0), std::invalid_argument);
    EXPECT_THROW(MarketOrder("AAPL", 1, true, -1), std::invalid_argument);
}

TEST(OrderConstructor, ContainsValidInput) {

    LimitOrder limitOrder = LimitOrder("AAPL", 1, true, 3);
    LimitOrder limitOrder2 = LimitOrder("AAPL", 1, true, 4);
    MarketOrder marketOrder = MarketOrder("AAPL", 3, true, 1);

    EXPECT_NE(limitOrder.getId(), limitOrder2.getId());
    EXPECT_NE(limitOrder.getId(), marketOrder.getId());



    




}