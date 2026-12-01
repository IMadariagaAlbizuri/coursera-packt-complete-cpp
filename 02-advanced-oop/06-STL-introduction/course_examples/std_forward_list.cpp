#include <iostream>
#include <forward_list>

void ForwardList(){
    std::forward_list<int> flist;
    for(int i = 0; i < 10; ++i){
        flist.push_front(i);
    }
    for (auto x : flist){
        std::cout << x << " ";
    }
    flist.insert_after(flist.begin(), 10); //It is inserted in the position after
    //the node selected -> In this case, at the second position
    flist.erase_after(flist.begin()); // This will erase the second positon
}

int main(){
    return 0;
}