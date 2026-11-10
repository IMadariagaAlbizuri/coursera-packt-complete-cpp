#include <iostream>
#include <fstream>
#include <string>

void Write(){
    std::ofstream out("test.txt");
    if(!out){
        std::cout << "Could not open file for writing" << std::endl;
        return;
    }
    std::string message{"C++ was invented by Bjarne"};
    for (char ch : message){
        out.put(ch);
    }
}

void Read(){
    std::ifstream input{"text.txt"};
    if(!input){
        std::cout << "Source file not found" << std::endl;
        return;
    }
    std::cout << "Current position is: "<< input.tellg() << std::endl;
    input.seekg(5, std::ios::cur);
    char ch{};
    while (input.get(ch)){
        std::cout << ch;
    }
}

int main(){
    Write();
    Read();
    return 0;
}

//By default when we read from a file. The reading will always start from the beginning.
//but what if we want to read and write from different position?
//The I/0 stream has an internal pointer that represent the position which the operation will be done in the file.
//Output stream -> put pointer
//Input stream -> get pointer

// For these pointers:
//Know the current position -> tellg / tellp -> On failure return -1.
//Change position -> seekg /seekp  -> two paarmeters. Position you want to add and possition it beggings.

//If the file does not exist, the fstream will not create it -> You need to manually do it.
//But ofstream it does create it, so we can do:
/*
std::fstream stream{"file.txt"};
if (!stream){
    std::ofstream out{"file.txt"};
    out.close();
    stream.open{"file.txt"};
} */