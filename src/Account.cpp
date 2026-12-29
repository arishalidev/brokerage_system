#include "Account.h"
#include <stdexcept>
#include <vector>
#include <utility>
#include <string>

Account::Account(const int startingBalance, const std::vector<std::pair<std::string, int>>& startingShares) {
    if (startingBalance < 0) {
        throw std::invalid_argument("Starting balance cannot be < 0");
    }

    this->balance = startingBalance;
    
    for (size_t i = 0; i < startingShares.size(); i++) {

        const std::string shareName = startingShares[i].first;
        const int shareCount = startingShares[i].second;

        if (shareCount < 0) {
            throw std::invalid_argument("Starting balance cannot be < 0");
        }

        if (this->shares.count(shareName)) {
            throw std::logic_error("Cannot initialize duplicate shares");
        }

        if (shareCount > 0) {
            this->shares[shareName] = shareCount;
        }
    }
}

void Account::priceUpdate(const std::string& symbol, const int price) {

}

void Account::addOrder(std::unique_ptr<Order> order) {
    
}

