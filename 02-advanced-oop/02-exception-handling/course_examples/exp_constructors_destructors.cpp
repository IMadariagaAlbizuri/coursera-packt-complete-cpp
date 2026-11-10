#include <iostream>

class Test{
    A *pA{};
    B b{};
    int *pInt{};
    char *pStr{};
    int *pArr{};
public:
    Test(){
        std::cout << "Test(): Acquiring resources" << std::endl;
        pA = new A;
        pInt = new int;
        throw std::runtime_error("Test(): Exception thrown in constructor");
        pStr = new char[1000];
        pArr = new int[50000];

    }
    ~Test(){
        std::cout << "Test(): Releasing resources" << std::endl;
        delete pA;
        delete pInt;
        delete[] pStr;
        delete[] pArr;
    }
};

// If a constructor throws an exception, then object initialization does not continue.
// As a result, any memory that was allocated for the object is automatically destroyed, but the destructor is not called.

class A {
public: 
    A() { std::cout << "A(): Acquiring resources" << std::endl; }
    ~A() { std::cout << "~A(): Releasing resources" << std::endl; }
};

class B {
public:
    B() { std::cout << "B(): Acquiring resources" << std::endl; }
    ~B() { std::cout << "~B(): Releasing resources" << std::endl; }
};

int main(){
    try{
        Test t;
    }
    catch (const std::runtime_error& e){
        std::cerr << "Error: " << e.what() << std::endl; //
    }
        return 0;
}

//All the concreate objects that are automatically created by the runtime,
//will be automatically destroyed, when the constructor throws an exception.

//But the memory that is allocated with new, will not be automatically destroyed, and the destructor will not be called.
//We must take care of it.

//How to fix it! -> Using smart pointers to manage the memory automatically.

// The destructors should never throw exceptions. If a destructor throws an exception, and another exception is already in flight, the program will terminate.
// If soo, the exception should be handled inside the destructor, and not propagated to the caller.