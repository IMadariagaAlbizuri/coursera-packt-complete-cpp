#include "Transaction.h"
#include <iostream>
#include "Checking.h"
#include <typeinfo>

void Transact(Account *pAccount) {
    std::cout << "Transaction started" << std::endl;
    std::cout << "Initial balance: " << pAccount->GetBalance() << std::endl;
    pAccount->Deposit(100);
    pAccount->AccumulateInterest();
    // We should always check if the pointer is actually pointing to a Checking object before downcasting it.
    Checking *pChecking = static_cast<Checking*>(pAccount);
    std::cout << "Minimum balance: " << pChecking->GetMinimunBalance() << std::endl;

    pAccount->Withdraw(170);
    std::cout << "Interest rate: " << pAccount->GetInterestRate() << std::endl;
    std::cout << "Final balance: " << pAccount->GetBalance() << std::endl;
}