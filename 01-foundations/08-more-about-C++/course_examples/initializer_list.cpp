// Important: Not to be confused with member initializer list
#include <iostream>
#include <initializer_list>
#include <cassert>

class Bag{
    int arr[10];
    int m_size{};
public:
    Bag(std::initializer_list<int> values){
        auto it = values.begin();
        while(it != values.end()){
            Add(*it);
            ++it;
        }
    }
    void Add(int value){
        assert(m_size<10);
        arr[m_size++]=value;
    }
    void Remove(){
        --m_size;
    }
    int operator [](int index){
        return arr[index];
    }
    int GetSize()const {
        return m_size;
    }
};
//It is a new syntax introduced by C++11

void Print(std::initializer_list<int> values){
    auto it = values.begin();
    //while (it!= values.end()){
    //    std::cout << *it++ << " ";
    //}
    for (auto x: values){
        std::cout << x << " ";
    }
}

int main(){
    int x{0};
    float y{3.1f};
    int arr[5]{3, 1, 3, 8, 2};
    std::string s{"Hello C++"};
    //Initializer list is a class template
    // We have to space for the type of elements that is going to store
    std::initializer_list<int> data = {1,2,3,4};
    auto values = {1,2,3,4};
    //Are continuously used with container classes, which are classes that 
    //can hold objects of other classes.

    //Bag b; 
    //What if we want to initialize with some predefine values 
    //We need to define it with the initializer list
    Bag b{3,2,1};
    b.Add(3);
    b.Add(1);
    b.Add(8);
    for(int i = 0; i<b.GetSize(); i++){
        std::cout << b[i] << " ";
    }
    return 0;
}