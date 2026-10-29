#include <iostream>

union Test {
    //By default the members of the function are public
    int x;
    char ch;
    double d;
    // Both this members will be store in the same memory
    //They size will be set by the largest member in the union
    Test(): ch{'a'} {
        std::cout << __FUNCSIG__ << std::endl;
    } //You can only initialize one value

    ~Test() {
        std::cout << __FUNCSIG__ << std::endl;
    }

};


int main(){
    std::cout << sizeof(Test) << std::endl;
    Test t;
    std::cout << t.ch << std::endl;
    t.x = 1000;

    return 0;
}