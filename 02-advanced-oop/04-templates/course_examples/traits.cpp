#include <iostream>
#include <type_traits>

//They are useful while working with templates
template<typename T>
T Divide(T a, T b){
    //Division only when they are floating types
    if(std::is_floating_point<T>::value ==false){
        std::cout << "Use floating point types only \n";
        return 0;
    }
    return a/b;
}

template<typename T>
void Check(T&&){
    std::cout << std::boolalpha;
    std::cout << "Is reference?" << std::is_reference<T>::values << std::endl;

    std::cout << "After removing" << std::is_reference<typename std::remove_reference<T>::type>::value << std::endl;
}
int main(){
    Check(5);
    int value{};
    Check(value);
    std::cout << std::boolalpha << "Is integral?"
     << std::is_integral<int>::value << std::endl;

     std::cout << Divide(5,2) << std::endl;
}