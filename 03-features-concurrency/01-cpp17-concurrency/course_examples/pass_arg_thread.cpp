#include <iostream>
#include <list>
#include <thread>
#include <string>

std::list<int> g_Data;
const int Size = 500000;

class String{
public:
    String(){
        std::cout << "String()" << std::endl;
    }
    String(const String &){
        std::count << "String(const)" << std::endl;
    }
    String & operator=(const String&){
        std::cout << "operator=(const String&)" << std::endl;
        return *this;    
    }
    ~String(){
        std::cout << "~String()" << std::endl;
    }
};
//The example: Down load a file from the internet 
// SAME APPLICATION BUT WITH THREADS and ARGUMENTS

void Download(std::string &file){
    std::cout << "[Downloader]Started download of file:" << file << std::endl;
    for (int i = 0; i < SIZE; ++i){
        g_Data.push_back(i);
    }
    std::cout << "[Downloader]Finished download" << std::endl;
}

int main(){
    std::string file{"cppcast.mp4"};
    std::cout << "[main]User started an operation"<<std::endl;
    std::thread thDownloader(Download, file); 
    std::cout <<"[main]User started another operation"
    if (thDownloader.joinable()){
        thDownloader.join(); 
    }
    return 0;
}
