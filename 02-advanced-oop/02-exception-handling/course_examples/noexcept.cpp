#include <iostream>

void Test(int x){
    throw x; // Throwing an exception of type int
} //No use noexcept

int Sum(int a, int b) noexcept(true) { // noexcept specifier indicates that this function does not throw exceptions
    //throw 3; -> This will rise an error.
    return a + b;
}

int Sum1(int a, int b) noexcept(noexcept(Test(a))) { // noexcept specifier indicates that this function may throw exceptions
    Test(a); // Throwing an exception
    return a + b;
}

int main() {
    std::cout << std::boolalpha << noexcept(Test(5) ) << std::endl; // Output: false
    try {
        int result = Sum(5, 10);
        int result1 = Sum1(5, 10); // This will throw an exception
        std::cout << "Sum: " << result << std::endl;
    } catch (...) { // Catching any exception
        std::cerr << "An unexpected error occurred!" << std::endl;
    }
    return 0;
}

//In C++ the destructor are always specified as noexcept(true) by default, which means that they are not allowed to throw exceptions. 

// The move operations in the class, they should also be marked with the 
//noexcept specifier.
//It is important because if you store the objects of such clause inside the container
//such as vector or list, in certain operations these containers may have to create copies of your object.
// But if you class supports move operations then they will prefer to use the move operations.

//However, they will use the move operations only if they have the noexcept true specifier.