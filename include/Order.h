#pragma once

#include <string>
#include <optional>
#include "OrderStatus.h"

class Order {
public:
    virtual std::optional<int> tryFill(int currentPrice) = 0;
    Order(const std::string symbol, int price, bool buy, int shares);
    size_t getId() const;
    std::string getSymbol() const;
    Status getOrderStatus() const;
    void setOrderStatus(const Status newStatus);
    bool getBuy() const;
    int getPrice() const;
    int getShares() const;

    virtual ~Order() = default;

private:
    static inline size_t totalOrders = 0;
    Status status_;
    std::string symbol_;
    int shares_;
    int price_;
    size_t id_;
    bool buy_;
 };

class LimitOrder : public Order {
public:
    using Order::Order;
    std::optional<int> tryFill(int currentPrice) override;
};

class MarketOrder : public Order{
    using Order::Order;
    std::optional<int> tryFill(int currentPrice) override;
};
