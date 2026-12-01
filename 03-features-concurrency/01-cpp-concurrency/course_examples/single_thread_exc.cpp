#include <iostream>
#include <list>
std::list<int> g_Data;
const int Size = 500000;
//The example: Down load a file from the internet

void Download(){
    std::cout << "[Downloader]Started download" << std::endl;
    for (int i = 0; i < SIZE; ++i){
        g_Data.push_back(i);
    }
    std::cout << "[Downloader]Finished download" << std::endl;
}

int main(){
    std::cout << "[main]User started an operation"<<std::endl;
    Download();
    std::cout <<"[main]User started another operation"
    return 0;
}

//If we run this, we see it takes some time to execute

//The main function was block until the Download was done!