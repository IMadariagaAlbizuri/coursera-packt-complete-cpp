#include <iostream>
#include <vector>
#include <mutex>

template<typename T>
class Data{
public:
    Data(const T &t) {}
};

//But some times you want to define your own deduction guides to help the compiler deduce the template arguments correctly.
Data(const char *) -> Data<std::string>;
Data(int) -> Data<long>;

int main(){
    Data d{5};
    Data d2{3.14f};

    Data d3=d2;
    auto d4 = new Data{"Hello"};

    std::pair<int, int> p{1, 2};
    auto p2 = std::make_pair(1, 2);

    std::pair p3{2, 5};
    std::vector v1{1, 2, 3};
    std::mutex m;
    std::lock_guard lock(m); ç

    //We do not have to specify the template arguments explicitly, the compiler deduces them from the constructor arguments.
    //That is called Class Template Argument Deduction (CTAD)
}