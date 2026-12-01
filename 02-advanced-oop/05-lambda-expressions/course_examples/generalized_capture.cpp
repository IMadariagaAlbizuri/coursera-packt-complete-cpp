#include <iostream>
#include <fstream>

int main(){
    int x{5};
    auto f = [y=x](int arg){
        return y + arg;
    } //This is generalized lambda capture! 

    std::cout << f(5) << std::endl;

    //Instead of only introducing x, we create a variable
    //with the x value to be used

    // When it is useful?
    //
    std::ofstream out("file.txt");
    auto write = [out=std::move(out)](int x) mutable{
        out << x;
    };
    write(200);
}