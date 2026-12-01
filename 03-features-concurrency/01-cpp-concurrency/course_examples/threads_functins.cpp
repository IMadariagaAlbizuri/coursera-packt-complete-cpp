#include <iostream>
#include <thread>
#include <Windows.h> //Windows API
void Process(){
    std::cout << "Threading" << std::this_thread::get_id() << std::endl;
    for (int i = 0; i<10; ++i){
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << i << ' ';
    }
}

int main(){
    std::thread t1(Process);
    HANDLE handle = t1.native_handle();
    SetThreadDescription(handle, L"MyThread");
    auto id = t1.get_id();
    std::cout << id << std::endl;

    int cores = std::thread::hardware_concurrency();
    std::cout << "Cores: "<< cores << std::endl;
    t1.join();
    return 0;
}

//This example only is able for Windows