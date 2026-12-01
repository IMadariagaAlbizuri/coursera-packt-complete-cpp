#include <iostream>
#include <deque>

void Deque(){
    std::deque<int> coll;
    for (int i=0; i<5; ++i){
        coll.push_back(i*10);
    }
    for (int i=0; i<5; ++i){
        coll.push_front(i*10);
    }
    coll[0]=100;
    for (int i = 0; coll.size(); ++i){
        std::cout << coll[i] << " ";
    }
    //However the standard way of accessing the elements, it is though the iterator
    auto itr = coll.begin();
    while(itr != coll.end()){
        std::cout << *itr++ << " ";
    }
    coll.insert(coll.begin(), 700); //These operation has performance implications
    coll.errase(coll.end()-5);
    coll.pop_back();
    call.pop_front();
}
int main(){
    Deque();
    return 0;
}