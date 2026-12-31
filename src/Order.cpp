#include "Order.h"

#include <stdexcept>
#include <string>
#include <optional>

Order::Order(const std::string symbol, int price, bool buy, int shares) 
: status_(Status::OPEN), symbol_(symbol), buy_(buy) {
    if (shares <= 0) {
        throw std::invalid_argument("Share count cannot be <= 0");
    }

    if (price <= 0) {
        throw std::invalid_argument("Price count cannot be <= 0");
    }

    id_ = totalOrders;
    totalOrders++;

    price_ = price;
    shares_ = shares;
}

size_t Order::getId() const {
    return id_;
}

std::string Order::getSymbol() const {
    return this->symbol_;
}

bool Order::getBuy() const {
    return buy_;
}

int Order::getPrice() const {
    return price_;
}

int Order::getShares() const {
    return shares_;
}

Status Order::getOrderStatus() const {
    return status_;
}

void Order::setOrderStatus(const Status newStatus) {
    this->status_ = newStatus;
}


std::optional<int> LimitOrder::tryFill(const int currentPrice) {

}

std::optional<int> MarketOrder::tryFill(const int currentPrice) {

}
