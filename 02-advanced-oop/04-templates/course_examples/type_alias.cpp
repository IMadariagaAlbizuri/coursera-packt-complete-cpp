#include <iostream>
#include <vector>
#include <list>

const char * GetErrorMessage(int errorNo){
    return "Empty";
}

//typedef const char *(*PFN)(int);
using PFN = const char *(*)(int); //This seems more natural

void ShowError(PFN){}

//typedef std::vector < std::list<std::string>> Names; //If we want to use it in different contest, we need to use aliases
template<typename T>
using Names = std::vector<std::list<T>>;

int main(){
    Names<std::string> names;
    PFN pfn = GetErrorMessage;
    ShowError(pfn); 
    return 0;
}