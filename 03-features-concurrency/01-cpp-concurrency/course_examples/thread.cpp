#include <iostream>
#include <list>
#include <thread>

std::list<int> g_Data;
const int Size = 500000;
//The example: Down load a file from the internet 
// SAME APPLICATION BUT WITH THREADS

void Download(){
    std::cout << "[Downloader]Started download" << std::endl;
    for (int i = 0; i < SIZE; ++i){
        g_Data.push_back(i);
    }
    std::cout << "[Downloader]Finished download" << std::endl;
}

int main(){
    std::cout << "[main]User started an operation"<<std::endl;
    std::thread thDownloader(Download); // A new thread is created
    //The main continues
    std::cout <<"[main]User started another operation"
    thDownloader.join(); //Make the main thread to wait the child thread
    //If we dont do that, at the end of the scope, the child thread will be destroyed
    //without running it!
    return 0;
}

//We can detach a thread! Now it can not join the main thread
//Like that the main thread does not wait for this thread to finish
//thDownloader.detach()
//A detach thread will automatically free its resources when ended.