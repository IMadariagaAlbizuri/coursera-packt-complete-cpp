#include "Checking.h"
#include <iostream>

Checking::Checking(const std::string& name, float balance, float minBalance) : Account(name, balance), m_MinBalance(minBalance) {
}

Checking::~Checking() {
}

void Checking::Withdraw(float amount) {
    if ((m_Balance - amount) > m_MinBalance){
        Account::Withdraw(amount); // Call the base class Withdraw method [Any child class can do it]
    }
    else {
        std::cout << "Insufficient funds to withdraw " << amount << " from account " << GetAccountNo() << std::endl;
    }
}

float Checking::GetMinimunBalance() const {
    return m_MinBalance;
}
