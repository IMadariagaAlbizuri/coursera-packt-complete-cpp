#include <iostream>

/*template<typename T, int size>
void Sort(T(&arr)[size]){
    for (int i = 0; i < size - 1; ++i){
        for (int j = 0; j < size -1; ++j){
            if (arr[j] < arr[j+1]){
                T temp = std::move(arr[j]);
                arr[j]=std::move(arr[j+1]);
                arr[j+1] = std::move(temp);
            }
        }
    }
} //We can not short in ascending order
*/

//But what if we want to use it for any kind of type -> The comparison should be able to perform 
//with any kind of data.

//It should be easy to apply with functions pointers

//using Comparator = bool(*)(int, int);
template<typename T, int size, typename Comparator>
void Sort(T(&arr)[size], Comparator comp){
    for (int i = 0; i < size - 1; ++i){
        for (int j = 0; j < size -1; ++j){
            if (comp(arr[j], arr[j+1])){
                T temp = std::move(arr[j]);
                arr[j]=std::move(arr[j+1]);
                arr[j+1] = std::move(temp);
            }
        }
    }
}

bool Comp(int x, int y){
    return x>y;
}

//If we want to short in descending order, we use Comp1
bool Comp1(int x, int y){
    return x < y;
}

struct Comp2{
    bool operator()(int x, int y){
        return x > y;
    }
};
//Also can be adapted to be used with strings

int main(){
    Comp(3,5);
    Comp2 comp;
    comp(3,5); //comp.operator()(3,5)
    int arr[]{1,6, 8, 4, 0};
    for (auto x : arr){
        std::cout << x << " ";
    }
    std::cout << std::endl;
    int offset = 5;
    Sort(arr, [](auto x, auto y){
        return x>y;
    });
    //The good thing is that the reader knows what the callback does
    // THE CODE BECOMES MORE READABLE
    for (auto x: arr){
        std::cout << x << " ";
    }
    std::cout << std::endl;

    int sum{};
    ForEach(arr, [&sum](auto &x){
        sum += x;
    }); // If I use [=] all variables are capture by value
    std::cout << "The sum is: " << sum << std::endl;
    return 0;
}

/* Disadvantages of function pointers:

1º - They point to global functions, which can not have a state.

2º - They cannot be optimized by the compiler.

The advantage of a function object as a callbakc, rather than a function pointer,
it is that it may be faster. Also, comp is an object, an instance of a structure, that means
it can have a state, so it is possible for us to store some state between different invocations of this function
*/

