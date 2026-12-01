#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <unordered_set>

class Employee{
    std::string m_Name;
    int m_Id;
    std::string m_ProgLang;
public:
    Employee(const std::string &n, int id, const std::string &pl):
    m_Name(n),
    m_Id(id),
    m_ProgLang(pl){

    }

    const std::string & GetName() const {
        return m_Name,
    }

    int GetId() const{
        return m_Id;
    }
    const std::string & GetProgrammingLanguage()const{
        return m_ProgLang;
    }
    bool operator <(const Employee &e)const{
        return m_Id < e.m_Id;
    }
};

void UserDefine(){
    std::vector<Employee> v{
        Employee{"Umar", 101, "C++"},
        Employee{"Bob", 202, "Java"},
        Employee{"Joey", 200, "C++"}
    };
    std::sort(v.begin(),v.end()); //Algorithm to sort the Employee form lower to bigger
    //First we need to define the < operator for our defined object

    //Sort based on the names -> Use the lambda expression
    std::sort(v.begin(),v.end(), [](const auto &e1, const auto &e2){
        return e1.GetName() < e2.GetName()
    })
    for (const auto &e : v){
        std::cout 
        << "Id:" << e.GetId()
        << " | Name:" << e.GetName()
        << " | Language:" << eGetProgrammingLanguage() << std::endl;
    }
    //Imagine counting the number of employee working in C++
    /*
    int cppCount{};
    for (const auto &e: v){
        if (e.GetProgrammingLanguage() == "C++")
            ++cppCount;
    }
    */
    //With the algorithm is faster and more readible
    int cppCount{};
    cppCount = std::count_if(v.begin(), v.end(), [](const auto &e){
        return e.GetProgrammingLenguage() == "C++";
    })
    std::count << "Count: " << cppCount << std::endl;

}
int main(){
    UserDefine();
    return 0;
}

//Depending on the user defined object, we will need to overload some operators or other
//Por example Unordered maps -> Also the hash function