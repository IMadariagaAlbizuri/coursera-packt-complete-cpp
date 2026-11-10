#include <iostream>
#include <fstream>
#include <string>
#include <experimental/filesystem>

int main(){
    using namespace std::experimental::filesystem;
    path source(current_path()); 
    source /= "io_copy.cpp";

    path dest(current_path());
    dest /= "Copy.cpp";

    std::ifstream input{source};
    if (!input){
        std::cout << "Source file not found" << std::endl;
        return -1;
    }
    std::ofstream output{dest};
    
    std::string line;
    while (!std::getline(input,line).eof()){
        output << line << std::endl;
    }
    input.close();
    output.close();
    return 0;
}

//We will learn about the text File Copying Utility
//This way we ONLY can copy TEXT files

