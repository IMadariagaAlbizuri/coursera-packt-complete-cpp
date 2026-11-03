#pragma once
#include <string>

class Account {
    std::string m_Name;
    int m_AccNo;
    static int s_ANGenerator;
protected:
    float m_Balance;
public:
    Account(const std::string& name, float balance);
    ~Account();
    const std::string GetName() const;
    float GetBalance() const;
    int GetAccountNo() const;

    virtual void AccumulateInterest();
    virtual void Withdraw(float amount);
    virtual void Deposit(float amount);
    virtual float GetInterestRate() const;
};

//With virtual functions, we can use the parent class pointer to call the child class methods.

//The concept we use here is called polymorphism. 
//It allows us to use the same interface for different underlying forms (data types). 
//In this case, we can use the Account class pointer to call the methods of the Checking and Savings classes, 
//which are derived from the Account class.