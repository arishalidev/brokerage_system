#pragma once
#include "OrderStatus.h"

class OrderUpdate() {
    virtual ~OrderUpdate() = default;
    virtual void orderUpdate(const int orderId, const OrderStatus orderStatus) = 0;
}
