#include <map>
#include <iostream>
#include <string>

void Map(){
    std::map<int, std::string> m{
        {1, "Superman"},
        {2, "Batman"},
        {3, "Green Lantern"}
    }; 
    //First is the type of the key, then of the value
    m.insert(std::pair<int, std::string>(8, "Aquaman"));
    m.insert(std::make_pair(6, "Wonder Woman"));

    //Access elements -> You can not modify a key, but yes its value
    m[0] = "Flash";

    auto itr = m.begin();
    std::cout << itr -> first << ":" << itr -> second << std::endl;
    for (const auto &x : m){
        std::cout << x.first << ":" << x.second << std::endl;
    }
    m.erase(1); //To erase, you only need the key
    m.find(1); // Find with the key -> Return the iterator

    //If in m[10] -> The key does not exist, it will insert it
}

int main(){
    Map();
    return 0;
}