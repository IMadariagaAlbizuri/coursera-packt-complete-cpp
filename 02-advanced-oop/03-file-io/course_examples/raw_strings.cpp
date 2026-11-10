#include <iostream>
#include <string>

int main(){
    // Normal string -> std::string filename{"C:\\temp\\newfile.txt"};
    // Raw string literal:
    std::string filename {R"(C:\temp\newfile.txt)"};
    std::cout << filename << std::endl;
    std::string message{R"MSG(C++ Introduced filesystem APY"(In C++17)")MSG"};
    std::cout << message << std::endl;
    return 0;
}

// To skip the special characters que use \\. If not, it will consider
// \n has a line skip and \t as tabular.

// Another option is to use raw string literals.
//This will not consider the special caracters.
//It is really useful when you are processing: html, xml or even paths or regular expressions.

//In Raw String, we can use delimiters. MSG, but you can not use backslashes 

