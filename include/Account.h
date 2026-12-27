#include "Observer.h"
#include <vector>
#include <utility>
#include <string>

class Account : public Observer {
public:
    Account(const int startingBalance = 0, const std::vector<std::pair<std::string, int>> startingShares = {});
    void priceUpdate(const std::string& symbol, const int price);

// Protected for testing
protected:
    std::vector<std::pair<std::string, int>> shares;
    int balance;
};