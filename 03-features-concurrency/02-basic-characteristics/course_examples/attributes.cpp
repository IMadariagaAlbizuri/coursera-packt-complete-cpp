//Examples of some attributes
#include <iostream>
[[deprecated("Use the new version instead")]]
int *CreateIntArray(size_t size){
    return new int[size];
}

template<typename T>
[[nodiscard]]
T * CreateIntArray(size_t size){
    return new T[size];
}

class [[nodiscard]] Number{

};

Number GetNumber(int x){
    return Number{};
}

class [[deprecated("This class is replaced by NewTest class")]]Test{

};

namespace [[deprecated("DO NOT USE")]]A{

}

int main(){
    auto p = CreateIntArray<int>(3);
    //Test t;
    //using namespace A;
}