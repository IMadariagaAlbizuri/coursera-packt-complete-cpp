#include <iostream>
#include <vector>


int main(){
    int arr[10]; //This array can not dynamically grow
    int *ptr = new int[10];
    for (int i = 0; i<10; ++i){
        ptr[i]=i*10;
    }

    //So, if we need dynamic behaviour, it is better to use
    //the vector type class
    std::vector<int> data{1,2,3};

    data.push_back(4); //Add as many elements as you want
    for (int i = 0; i<5; ++i){
        data.push_back(i*10);
    }

    //Access
    data[0]=100;
    for(int i = 0; i < data.size(); ++i){
        std::cout << data[i] << " ";
    }
    for(auto x: data){
        std::cout << x << " ";
    }
    //Using the iterator class
    auto it = data.begin();
    std::cout << *it;
    //Move with the operator
    ++it;
    --it;
    it = it +5; 

    //Delete
    it = data.begin();
    data.erase(it);

    //Insert
    it = data.begin();
    data.insert(it,100); //First argument is the position using the iterator, the second the value

    //IT IS MUCH EASIER TO USE THAN DYNAMICS ARRAYS
    
    return 0;
}