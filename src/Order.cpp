#include "Order.h"

#include <stdexcept>
#include <string>
#include <optional>

Order::Order(const std::string symbol, const int shares) 
: status_(Status::OPEN), symbol_(symbol) {
    if (shares <= 0) {
        throw std::invalid_argument("Share count cannot be <= 0");
    }

    id_ = totalOrders;
    totalOrders++;
}

size_t Order::getId() const {
    return id_;
}

std::string Order::getSymbol() const {
    return this->symbol_;
}

std::optional<int> LimitOrder::tryFill(const int currentPrice) {

}

std::optional<int> MarketOrder::tryFill(const int currentPrice) {

}
