#include "Account.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <unordered_map>

class AccountTest : Account {
public:
    using Account::Account;

    int getBalance() const {
        return this->balance;
    }

    std::unordered_map<std::string, int> getShares() const {
        return this->shares;
    }
};

TEST(Account, RejectsNegative) {
    EXPECT_THROW(AccountTest(-1), std::invalid_argument);
    EXPECT_THROW(AccountTest(0, {{"A", -1}}), std::invalid_argument);
    EXPECT_THROW(AccountTest(0, {{"B", 3}, {"A", -1}}), std::invalid_argument);
}

TEST(Account, ZeroSharesDontPopulate) {
    using Shares = std::unordered_map<std::string, int>;
    AccountTest account(0, {{"A", 0}});
    EXPECT_EQ(account.getShares(), Shares{});

    AccountTest account2(0, {{"A", 0}, {"B", 2}});
    EXPECT_EQ(account2.getShares(), Shares({{"B", 2}}));
}

TEST(Account, ThrowsOnDuplicate) {
    EXPECT_THROW(AccountTest(0, {{"A", 5}, {"A", 3}}), std::logic_error);
    EXPECT_THROW(AccountTest(0, {{"A", 5}, {"A", 0}}), std::logic_error);
}

TEST(Account, AccountContainsCorrectInfo) {
    using Shares = std::unordered_map<std::string, int>;

    AccountTest account(10, {{"A", 1}, {"B", 1}});
    EXPECT_EQ(account.getShares(), Shares({{"A", 1}, {"B", 1}}));
    EXPECT_EQ(account.getBalance(), 10);

    AccountTest account2(0, {{"A", 3}, {"B", 5}});
    EXPECT_EQ(account2.getBalance(), 0);
    EXPECT_EQ(account2.getShares(), Shares({{"A", 3}, {"B", 5}}));

    AccountTest account3(12);
    EXPECT_EQ(account3.getBalance(), 12);
    EXPECT_EQ(account3.getShares(), Shares{});

    AccountTest account4;
    EXPECT_EQ(account4.getBalance(), 0);
    EXPECT_EQ(account4.getShares(), Shares{});
}

/*
Test for create account order
- check balance / shares of account
    -> rejects if invalid
    -> Set order to Rejected
    -> Notify User, BrokerageSystem


If valid:
    add to map of vector of orders

    A -> 50

    Subject : Account
    Object : User, broker

*/
