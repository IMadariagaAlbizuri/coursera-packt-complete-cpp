#include <iostream>
#include <type_traits>

template<typename T>
void Print(const T &value){
    if constexpr(std::is_pointer_v<T>){
        std::cout << *value << std::endl;
    }
    else if constexpr(std::is_array_v<T>){
        for(const auto &element : value){
            std::cout << element << std::endl;
        }
    }
    else{
        std::cout << "Value: " << value << std::endl;
    }
    std::cout << value << std::endl;
}

template<typename T>
std::string ToString(T value){
    if constexpr(std::is_arithmetic_v<T>){
        return std::to_string(value);
    }
    else{
        return std::string(value);
    } //This statement is discarded for non-arithmetic types
}

void CheckMode(){
    if constexpr(sizeof(void *) == 4){
        std::cout << "32-bit mode" << std::endl;
    }
    else if constexpr(sizeof(void *) == 8){
        std::cout << "64-bit mode" << std::endl;
    }
}


int main(){
    int value = 42;
    Print(&value); // This will print the address of the variable, not the value itself
    int arr[] = {1, 2, 3}; //This will print the array address, not the elements
    Print(arr);
    int value = 5;
    auto s = ToString(value);
    Print(s);
}