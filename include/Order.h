#pragma once

#include <string>
#include <optional>

enum class Status{
    OPEN, FILLED, CANCELLED, REJECTED
};

class Order {
public:
    virtual std::optional<int> tryFill(int currentPrice) = 0;
    Order(const std::string symbol, const int shares);
    size_t getId() const;
    std::string getSymbol() const;

    virtual ~Order() = default;

protected:
    static inline size_t totalOrders = 0;
    Status status_;
    std::string symbol_;
    int shares_;
    size_t id_;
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
