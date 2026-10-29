#include <iostream>

/*int GetNumber(){
    return 42;
}*/

//In this case, to be able to use GetNumber we need to use the constexp
constexpr int GetNumber(){
    return 42;
}

constexpr int Add(int x, int y){
    return x+y;
}

int main(){
    //This is evaluated at compile time, not at run time
    constexpr int i = 10; // constexpr int i = GetNumber() -> will crash as it is compile at run time
    constexpr int m = GetNumber();
    int arr[1];

    const int j = 5;
    int arr1[j];

    constexpr int sum = Add(3,5);

    int sum2 = Add(4,1); //How it will behave as a normal function, not as a constexpr
    return 0;
}

/*If we want to create a constexpr function, it must only
accept and return literal types: void, scalar types (int, float, char), references, etc...


Should contain only single line statement that should be a return statement.
Now you can have conditionals statement inside constexpr functions.
*/