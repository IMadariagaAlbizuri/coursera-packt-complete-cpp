#include <iostream>
#include <fstream>
#include <string>

void Write(){
    std::ofstream out{"data.txt"}; //Open the stram
    out << "Hello World" << std::endl;
    out << 10 << std::endl;
    out.close(); //We should always close
}

void Read(){
    std::ifstream input; //{"data.txt"};
    input.open("data.txt");
    if (input.fail()){
        std::cout << "Could not open the file" << std::endl;
        return;
    }
    if(!input.is_open()){
        std::string message;
        std::getline(input, message);
        int value{};
        input >> value;
        input.close();
        std::cout << message << ":" << value << std::endl;
    }
    if (input.good()){
        std::cout << "I/O operations are successful" << std::endl;
    }
}
int main(){
    Write();
    Read();
    return 0;
}

//Instead of using the constructor for opening the files. You can also use
//a function called as Open. -> It is present in both stream classes

//How to handel error with stream I/O.

//Example -> WRONG NAME -> is_open()

//It has some stream state flags to handle errors.