#pragma once

#include "Observer.h"
#include <string>

class User : public Observer {
public:
    void priceUpdate(const std::string& symbol, const int price) override;
    User(const std::string& name);
private:
    std::string name_;
};

