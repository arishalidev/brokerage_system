#pragma once
#include "OrderStatus.h"
#include "Order.h"

class OrderUpdate {
public:
    virtual ~OrderUpdate() = default;
    virtual void orderUpdate(std::shared_ptr<Account> order, const Status newStatus, const std::string& symbol, const int orderId) = 0;
};
