#include "User.h"
#include <string>
#include <iostream>

User::User(const std::string& name) : name_(name) {}

void User::priceUpdate(const std::string& symbol, const int price) {
    std::cout << "Followed stock " << symbol << " has moved price!" << std::endl;
}
