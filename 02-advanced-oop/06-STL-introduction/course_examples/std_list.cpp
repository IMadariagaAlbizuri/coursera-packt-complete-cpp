#include <iostream>
#include <list>

void List(){
    std::list<int> list1;
    for(int i = 0; i<5; ++i){
        list1.push_back(i*10);
    }
    //You can not do list1[4], as it does not provide random access
    //You need to use iterators
    auto itr = list1.begin();
    while(itr != list1.end()){
        std::cout << *itr++ << " ";
    }
    //Insertion and deletion takes constant time
    //That is why list is great for this
    itr.begin();
    coll.insert(itr, 800);
    coll.erase(itr);
}
int main(){
    List();
    return 0;
}