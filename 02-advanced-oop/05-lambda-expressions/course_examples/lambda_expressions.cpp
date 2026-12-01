#include <iostream>

template<typename T>
struct Unnamed{
    T operator()(T x, T y)const {
        return x + y;
    }
};

int main(){
    auto fn = [](){
        std::cout << "Welcome to Lambda Expressions" << std::endl;
    };
    fn();
    std::cout << typeid(fn).name() << std::endl;

    
    /*auto sum = [](int x, int y){
        return x+y; 
    };*/
    //If the lambda expression has multiple returns type, you need to specify it.
    // Else, it is not necessary

    //Also, the lambda expression can work with any type
    // With generic lambda 
    auto sum = [](auto x, auto y){
        return x+y; 
    };
    std::cout << "Sum is:" << sum(5,2) << std::endl;
    Unnamed n;
    std::cout << "Sum is also: "<< n(5,2) << std::endl;
    return 0;
}

