#include <string>
#include <map>
#include <iostream>
struct Person{
    std::string m_Name;
    int m_Age;
    Person() = default;
    Person(const std::string& name, int age) : m_Name(name), m_Age(age) {}
};

struct s1{
    int arr1[3];
    char ch1[256];
};

int main(){
    s1 s;
    auto [s1, s2] = s; //This array does not decay when you use structured bindings

    Person p("Alice", 30);
    /*auto age = p.m_Age;
    auto name = p.m_Name;
    */
    auto &[name, age] = p; //This is structured binding in C++17
    //The only qualifier that can be used are const and volatile
    age = 10;
    std::cout << "Name: " << p.m_Age << std::endl;

    std::pair <int,int> p1(3,5);
    auto [key, value] = p1;

    std::map<int, std::string> errorInfo{
        {1, "Error 1"},
        {2, "Error 2"},
        {3, "Error 3"}
    };
    for (auto err: errorInfo){
        std::cout << "Error Code: " << err.first << ", Message: " << err.second << std::endl;
    }

    for (auto [code, message]: errorInfo){
        std::cout << "Error Code: " << code << ", Message: " << message << std::endl;
    }

    int arr[]={1, 2, 3};
    auto [a, b, c] = arr;
    std::cout << "a: " << a << ", b: " << b << ", c: " << c << std::endl;
    auto arr2 = arr; //This is now a pointer -> it decays to a pointer

};