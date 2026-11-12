#include <iostream>
#include "Integer.h"
/*
template<typename T>
void Print(std::initializer_list<T> args){
    for (const auto &x: args){
        std::cout << x << " ";
    }
}
*/
//As it is a initializer list, the arguments inside must be of the same type
// This is where variadic templates can step in.
// Thanks to this, we can write function that accept any type and any number of arguments.

void Print(){
    std::cout << std::endl;
}

//Template parameter pack
template<typename T,typename...Params>
//Function parameter pack
void Print(T &&a, Params&&... args){
    //We need recursion to access the elements
    //std::cout << sizeof...(args) << std::endl;
    //std::cout << sizeof...(Params) << std::endl;
    std::cout << a;
    if (sizeof...(args) != 0){
        std::cout << ",";
    }
    Print(std::forward<Params>(args)...);
}

int main(){
    //Print(1,2.5,5,3,"4");
    Integer val{1};
    Print(0, val, Integer{2});
    return 0;
}

/*
1. Case -> Print(1,2.5,3,"4"); 
2. The next call will be -> Print(2.5, 3, "4");
3. The next -> Print(3, "4");
4. The next -> Print("4")
5. Last -> Print()

The number of arguments is reduced in every invoke.
*/