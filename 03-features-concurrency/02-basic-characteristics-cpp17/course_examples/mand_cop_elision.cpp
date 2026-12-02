#include <iostream>

class Number{
public:
    Number(int value) {
        std::cout << "Parameterized ctor\n";
    }
    Number(const Number&){
        std::cout << "Copy ctor\n";
    }
    Number(Number &&){
        std::cout << "Move ctor\n";
    }
};

void Foo(Number n) {
}

Number Create(){
    Number n(0);
    return n;
}

template<typename T, typename... Args>
T Create(Args&&... args) {
    return T{args...};
}

int main(){
    Number n1 = 3; //Here will apply copy elision
    Foo(Number(3));

    auto n2 = Create(); //Here will apply copy elision
    auto n3 = Create<Number>(3); //Here will apply copy elision
}

//To access that value, the compiler will create a temporary object and then move it into the target variable.
//In all of these cases, the temporary is alighted

//The program is to see if the copy or move constructors are invoked
//With copy elision we avoid unnecessary copies and moves, directly constructing the object in the target location.