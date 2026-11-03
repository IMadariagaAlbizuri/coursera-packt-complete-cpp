#pragma once
#include "Account.h"

class Checking : 
    public Account {
    float m_MinBalance;
public:
    Checking(const std::string& name, float balance, float minBalance);
    //using Account::Account; Inherit the constructor from the base class
    ~Checking();
    void Withdraw(float amount);
    float GetMinimunBalance() const;
};

//We can not use inherit the constructor from the base class if we want to add more parameters to the constructor of the derived class.
// In that case, we will have to create a new constructor in the derived class and call the base class constructor from it.
//For example in the Savings class, we have to add a new parameter for the interest rate, 
//so we have to create a new constructor in the Savings class and call the base class constructor from it.