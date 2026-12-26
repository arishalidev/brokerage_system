#pragma once
#include <string>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void priceUpdate(const std::string& symbol, const int price) = 0;
};
