#include <iostream>

auto Sum(){
    return 0;
}

template<typename T, typename... Args>
auto Sum(T t, Args... args){
    return t + Sum(args...);
}

/*
How the recursion works:
 Sum(1, 2, 3, 4, 5)
 1 + Sum(2, 3, 4, 5)
 1 + 2 + Sum(3, 4, 5)
 1 + 2 + 3 + Sum(4, 5)
 1 + 2 + 3 + 4 + Sum(5)
 1 + 2 + 3 + 4 + 5 + Sum()
 1 + 2 + 3 + 4 + 5 + 0

 We can also express it in a different way:
 1+(1+(2+(3+(4+(5+(0))))))

 THIS IS ALSO CALLED FOLDING, REDUCE OR ACCUMULATE
 */


template<typename... Args>
auto Sum2(Args... args){
    //return (args + ...); //This is using the right fold expression in C++17
    return (... + args); //This is using the left fold expression in C++17
} 

/*
Unary right fold: (args + ...)
Sum(1, 2, 3, 4, 5)
1 + (2 + (3 + (4 + (5 + 0)))))

Unary left fold: (... + args)
Sum(1, 2, 3, 4, 5)
((((1 + 2) + 3) + 4) + 5)
*/

template<typename... Args>
auto Sum3(Args... args){
    //return (args + ... + 0);  //This is using the binary right fold expression in C++17
    return (0 + ... + args); //This is using the binary left fold expression in C++17
} 

/*
Binary right fold: (args + ... + 0)
Sum(1, 2, 3, 4, 5)
1 + (2 + (3 + (4 + (5 + 0)))))

Binary left fold: (0 + ... + args)
Sum(1, 2, 3, 4, 5)
((((0 + 1) + 2) + 3) + 4) + 5)
*/

/* List of operators that can be used in fold expressions:
   +, -, *, /, %, &, |, ^, <<, >>, ==, !=, <, >, <=, >=, 
   
   && - true,
   || - false,
   , - void,
   Others - ill-formed
*/

template<typename... Args>
bool Anyoff(Args... args){
    return (... || (args % 2 == 0)); //This is using the right fold expression in C++17
} //Anyoff checks if any of the arguments are even

template<typename... Args>
bool AllEven(Args... args){
     //AllEven checks if all of the arguments are even
    return (... && (args % 2 == 0)); //This is using the right fold expression in C++17
}

int main(){
    std::cout << Sum(1, 2, 3, 4, 5) << std::endl;

    std::cout << std::boolalpha;
    std::cout << "Any even?" << Anyoff(1, 2, 3, 4, 5) << std::endl;
    std::cout << "All even?" << AllEven(1, 2, 3, 4, 5) << std::endl;
}