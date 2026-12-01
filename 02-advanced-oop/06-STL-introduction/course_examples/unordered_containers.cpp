#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <hash>

void UnSet(){
    std::unordered_set<std::string> coll;
    coll.insert("Hulk");
    coll.insert("Batman ");
    coll.insert("Green Lantern");
    coll.insert("The Flash");
    coll.insert("Wonder Woman");
    coll.insert("Iron Man");
    coll.insert("Iron Man");
    coll.insert("Iron Man");
    coll.insert("Wolverine");
    coll.insert("Dr. Strange");
    coll.insert("Hawkman");
    for (const auto x : coll){
        std::cout << "Bucket #:" << coll.bucket(x) << " contains : " << x << std::endl;
    }
    std::cout << "Bucket count: " << coll.bucket_count() << std::endl;
    std::cout << "Number of elements: " << coll.size() << std::endl;
    std::cout << "Load factor: " << coll.load_factor() << std::endl;
}

void UnMap(){
    std::unordered_map<std::string, std::string> coll;
    coll["Batman"] = "Bruce Wayne";
    coll["Superman"] = "Clark Kent";
    coll["Hulk"] = "Bruce Banner";
    for (const auto x : coll){
        std::cout <<"Bucket #:" << coll.bucket(x.first) << " ->" << x.first << ":" << x.second <<  std::endl;
    }
}//It does not allow duplicates -> use unordered_multimap

//Custom hash function
class Employee{
    std::string m_Name;
    int m_Id;
public:
    const std::string & GetName() const {
        return m_Name;
    }
    int GetId() const{
        return m_Id;
    }
}

struct EmployeeHash{
    size_t operator()(const Employee & emp)const{
        auto s1 = std::hash<std::string>{}(emp.GetName());
        auto s2 = std::hash<int>{}(emp.GetId());
        return s1 ^ s2;
    }
};

struct EmpEquality{
    bool operator()(const Employee &e1, const Employee e2) const{
        return e1.GetId() == e2.GetId();
    }
}

void Hashes(){
    std::hash<std::string> h;
    std::cout << "Hash: " < h{"Hello"} << std::endl;
    std::unordered_set<Employee, EmployeeHash, EmpEquality> coll;
    coll.insert(Employee("Umar", 123));
    coll.insert(Employee("Bob", 678));
    coll.insert(Employee("Joey", 612));

    for(const auto &x: coll){
        std::cout << x.GetId() << ":" << x.GetName() << std::endl;
    }
}

//When the load factor tends to 1 -> The performance degrades.
int main(){
    UnSet();
    UnMap();
    Hashes();
    return 0;
}