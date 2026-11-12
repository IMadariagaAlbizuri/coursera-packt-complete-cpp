#include <iostream>

template<typename T>
T Max(T x, T y){
    std::cout << typeid(T).name() << std::endl;
    return x > y ? x : y;
}
//For character types Explicit instatiation -> should be defined in .cpp
template char Max(char x, char y); 

//Explicit specialization
template<> const char * Max(const char *x, const char *y){
    std::cout << "Max<const char*>()" << std::endl;
    return strcmp(x,y) > 0 ? x : y;
}


template<int size>
void Print(){
    char buffer[size];
    std::cout << size << std::endl;
}

/*template<typename T>
T Sum(T *parr, int size){
    T sum();
    for (int i = 0; i < size; ++i){
        sum += parr[i];
    }
    return sum;
}
*/

// Non-type template arguments must be always constant.
//Also you can pass arrays to function with out specifying their size.
template<typename T, int size>
T Sum(T (&parr)[size]){
    T sum();
    for (int i = 0; i < size; ++i){
        sum += parr[i];
    }
    return sum;
}

int main(){
    //Max(3, 5.5f);-> This will lead to an error
    Max(static_cast<float>(3), 5.5f);
    Max<double>(3,6.2); //Define the type directly
    int (*pfn)(int, int) = Max; // The address of the Max function for integer types
    
    //Lets use the Max function to compare strings
    const char *b{"B"};
    const char *a{"A"};
    //We want to compare the ASCII Values, not their addresses
    auto s = Max(a,b);
    std::cout << s << std::endl;
    Print<3>();
    int arr[]{3,1,9,7};
    int (&ref)[4]= arr;
    int sum = Sum(arr);
    std::cout << sum << std::endl;
    return 0;
}

