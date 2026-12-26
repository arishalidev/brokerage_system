#pragma once

class Observer {
public:
    virtual ~Observer() = default;
    virtual void priceUpdate() = 0;
};
