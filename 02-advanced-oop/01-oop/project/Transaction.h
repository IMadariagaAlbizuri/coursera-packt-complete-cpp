#pragma once
#include "Account.h"

//void Transact(Checking *pAccount);

//The Transact function takes a pointer to a Checking account and performs a series of transactions on it. 
//It is hardcoded, so it only works with Checking accounts.

//To fix it, we define it with the parent class.

void Transact(Account *pAccount);

//Now we can use the the Transaction function with any child class of Account, such as Checking or Savings.
//Howeever, to use the correct methods of the child class, we need to use virtual functions in the parent class.
