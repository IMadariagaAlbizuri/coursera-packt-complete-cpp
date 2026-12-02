#include <iostream>
#include <list>
#include <thread>
#include <string>
#include <mutex>
std::list<int> g_Data;
const int Size = 10000;
std::mutex g_Mutex;

//SHARE DATA BETWEEN THREADS

void Download(){
    for (int i = 0; i < SIZE; ++i){
        std::lock_guard<std::mutex> mtx(g_Mutex);
        g_Data.push_back(i);
        if(i==500){
            return;
        }
    }
}

void Download2(){
    for (int i = 0; i < SIZE; ++i){
        std::lock_guard<std::mutex> mtx(g_Mutex);
        g_Data.push_back(i);
    }
}

int main(){
    std::thread thDownload(Download);
    std::thread thDownload2(Download2);
    thDownload.join();
    thDownload2.join();
    std::cout << g_Data.size() << std::endl;
    return 0;
}