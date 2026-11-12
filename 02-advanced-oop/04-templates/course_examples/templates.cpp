#include <iostream>

/*int Max(int x, int y){
    return x > y ? x : y;
} //We need to overwirte it to use it for different types of data
*/
// It will be too tedious.

//To solve this, lets create a template
template<typename T>
T Max(T x, T y){
    return x>y ? x:y;
}

int main(){
    auto num = Max(3.3f,5.8f);
    std::cout << num << std::endl;
    auto num2 = Max(3, 5);
    std::cout << num2 << std::endl;
    return 0;
}

//The compiler will automatically deduce the type to be used, in this case T

//The compiler will generate the function for only those types that are used