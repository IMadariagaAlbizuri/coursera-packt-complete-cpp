#include <future>
#include <iostream>
#include <thread>

//Here we will se std::future functions
int Operation(int count){
    using namespace std::chrono_literals;
    int sum{}; //This is the shared state
    for(inti = 0; i< count; ++i){
        sum += 1;
        std::cout << ".";
        std::this_thread::sleep_for(300ms);
    }
    return sum;
}

int main(){
    using namespace std::chrono_literals;
    std::future<int> result = std::async(std::launch::async, Operation, 10); //It is available 
    std::this_thread::sleep_for(1s);
    std::cout << "main() thread continues execution...\n";
    if(result.valid()){
        result.wait(); //Simply waits until the shared state is ready
        auto status = result.wait_for(1s);
        switch (status){
        case std::future::deferred;
            std::cout << "Taks is synchronous\n"; 
            break;
        case std::future::ready;
            std::cout << "Result is ready\n";
            break;
        case std::future::timeout;
        std::cout << "Taks is still running\n";
            break;
        }
        auto timepoint = std::chrono::system_clock::now();
        timepoint += 1s;
        auto status = result.wait_until(timepoint);
        switch (status){
        case std::future::deferred;
            std::cout << "Taks is synchronous\n"; 
            break;
        case std::future::ready;
            std::cout << "Result is ready\n";
            break;
        case std::future::timeout;
        std::cout << "Taks is still running\n";
            break;
        }
        auto sum = result.get()
        std::cout << sum << std::endl;
    }
}

//Wait and get, block the thread.

//Lets say we dont to wait, but to check some times if the shared state is available
//For that we use wait_for() and then check the status

//wait_until accepts a time point -> it is like an alarm