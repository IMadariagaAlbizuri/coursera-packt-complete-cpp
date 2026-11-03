/* Banking System:

We will create a project that helps the bank to manage their accounts.
The customers can perform common operations on their accounts, such as:
- withdraw money
- deposit money
- checking balance
- etc.

The bank will also use this software to perform common administrative tasks on the accounts.
For example, every quarter, the bank will calculate the interest for each account and add it to the balance.

They will be a main Account class and the other classes will inherit from it. 
For example, we will have a SavingsAccount class and a CheckingAccount class.
*/

#include <iostream>
#include "Account.h"
#include "Checking.h"
#include "Transaction.h"

int main(){
    Account acc("Bob", 1000);
    std::cout << "Initial balance: " << acc.GetBalance() << std::endl;
    acc.Deposit(200);
    acc.Withdraw(380);
    std::cout << "Balance: " << acc.GetBalance() << std::endl;
    Checking acc2("Alice", 1000, 50);
    acc2.Withdraw(800);
    Checking acc3("Charlie", 100, 25);
    //Transact(&acc3);
    std::cout << "Size of Account: " << sizeof(Account) << std::endl; 
    //The virtual pointer takes 8 bytes on a 64-bit system, so the size of the Account class is 32 bytes (24 bytes for the data members + 8 bytes for the virtual pointer).
    Checking ch("David", 100, 60);
    Account *pAcc = &ch; // Upcasting -> This works because Checking is derived from Account
    pAcc->Withdraw(50); // This will call the Withdraw method of the Checking class

    Checking *pCh = static_cast<Checking*>(pAcc); // Downcasting -> This works because pAcc is actually pointing to a Checking object
    // To use Account pointer to access the Checking class, we need to use downcasting to a Checking pointer.

    //Typeinfo
    int i{};
    float f{};
    const std::type_info& ti = typeid(i);
    std::cout <<ti.name() << std::endl; // Output: int
    const std::type_info& ti1 = typeid(f);
    std::cout <<ti1.name() << std::endl; // Output: float

    // The type of the pointer that is pointer to any object
    const std::type_info& ti2 = typeid(*pAcc);
    std::cout <<ti2.name() << std::endl; // Output: Checking
    if(ti2 == typeid(Checking)){
        std::cout << "pAcc is pointing to a Checking object" << std::endl;
    }
    else{
        std::cout << "pAcc is not pointing to a Checking object" << std::endl;
    }

    Checking *pCh2 = dynamic_cast<Checking*>(pAcc); // Downcasting using dynamic_cast
    if(pCh2 != nullptr){
        std::cout << "pAcc is pointing to a Checking object" << std::endl;
        Transact(pCh2); // Now we can use the Transaction function with the Checking object
    }
    else{
        std::cout << "pAcc is not pointing to a Checking object" << std::endl;
    }
    return 0;

}