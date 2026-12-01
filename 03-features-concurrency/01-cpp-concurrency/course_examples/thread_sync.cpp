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
        g_Mutex.lock();
        g_Data.push_back(i);
        g_Data.unlock();
    }
}

void Download2(){
    for (int i = 0; i < SIZE; ++i){
        g_Mutex.lock();
        g_Data.push_back(i);
        g_Mutex.unlock()
    }
}

int main(){
    std::thread thDownload(Download);
    std::thread thDownload2(Download2);
    //One mode -> Make the data global
    thDownload.join();
    thDownload2.join();
    std::cout << g_Data.size() << std::endl;

    //This generates an error, two thread introduce information at the same time
    //This is called a race condition!
    return 0;
}


//Now the data is synchronized!