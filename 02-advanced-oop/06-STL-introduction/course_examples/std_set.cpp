#include <iostream>
#include <set>

void Set(){
    //Its automatically use the less operator, if we want to store in ascending order
    //std::set<int, std::greater<int>> 
    std::set<int> s{8,2,0,9,5}; //will internally store in the descending manner
    s.insert(1);
    s.insert(3);

    //You can not modify the elements directly
    auto itr = s.begin();
    // *itr = 3; //This is not possible
    while (itr != s.end()){
        std::cout << *itr++ << " ";
    }
    //You can erase based on value or position
    s.erase(0); //This is value 
    s.erase(s.begin());
    s.find(9); //It returns the iterator to the element
}

//Set do not allow duplicates, but multiset does
//std::multiset<int> mset;

//How to search in a multiset -> 
//auto found = s.equal_range(3)
//It return a (x,y) -> where the x is the first element 3 and the y is the last

int main(){
    return 0;
}