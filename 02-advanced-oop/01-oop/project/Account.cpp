#include "Account.h"
#include <iostream>

int Account::s_ANGenerator = 1000;

Account::Account(const std::string &name, float balance): 
m_Name(name), m_Balance(balance) {
    m_AccNo = ++s_ANGenerator;
    std::cout << "Account(const std::string &, float)" << std::endl;
}

Account::~Account() {
    std::cout << "Account(const std::string &, float)" << std::endl;
}

const std::string Account::GetName() const {
    return m_Name;
}

float Account::GetBalance() const {
    return m_Balance;
}

int Account::GetAccountNo() const {
    return m_AccNo;
}

void Account::AccumulateInterest() {}

void Account::Withdraw(float amount) {
    if (m_Balance >= amount) {
        m_Balance -= amount;
    } else {
        std::cout << "Insufficient funds" << std::endl;
    }
}

void Account::Deposit(float amount) {
    m_Balance += amount;
}

float Account::GetInterestRate() const {
    return 0.0f;
}