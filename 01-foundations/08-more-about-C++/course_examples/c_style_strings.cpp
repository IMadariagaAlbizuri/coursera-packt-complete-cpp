#include <iostream>
#include <string>

const char * Combine(const char *pFirst, const char *plast){
    //Need to read the first name and last name of a user, and combine them
    char *fullname = new char[strlen(pFirst)+strlen(plast)];
    strcpy(fullname, pFirst);
    strcat(fullname, plast);
    return fullname;
}

std::string Combine(const std::string &first, const std::string &last){
    std::string fullname = first + last;
    return fullname;
}

int main(){
    //char first[10];
    //char last[10];
    //std::cin.getline(first, 10);
    //std::cin.getline(last,10);

    //const char *pFullName = Combine(first,last);

    //std::cout << pFullName << std::endl;
    //delete[] pFullName;

    std::string first;
    std::string last;

    std::getline(std::cin, first);
    std::getline(std::cin, last);

    //std::string fullname = first+ last;
    std::string fullname = Combine(first, last);

    // 

    std::cout << fullname <<std::endl;

    // If you access to the internal raw string
    // You can still access using the c_str -> which returns a raw string
    printf("%s",fullname.c_str());
    return 0;
}

// In general it is very difficult to work with strings in C++
void UsingStdStrinf(){
    //Initialize & assign

    /*C++ provides a class called a string, which wraps a raw string
     and provides functions, through which we can manipulate the raw string
     with out having to deal with it directly
    */ 

    //Initialize and assing
    std::string s = "Hello";
    s = "Hello";

    //Access the charaters
    s[0]='W';
    char ch = s[0];

    std::cout << s <<std::endl;
    std::cin>> s;

    std::getline(std::cin, s);

    //Size
    s.length();

    //Inserct string or concatenate
    std::string s1{"Helo"}, s2{"World"};
    s = s1 + s2;
    s += s1;

    s.insert(6, "Worlds");

    //Comparison
    if(s1 != s2){

    }

    //Removal
    s.erase();
    s.erase(0,5); //Erase the first 5 caracters
    s.clear();

    //Search
    auto pos = s.find("World", 0); //The number is the offset
    if(pos != std::string::npos){
        //Found
    }
}

//Dealing with standard strings is much more easier than dealing with raw strings directly!
