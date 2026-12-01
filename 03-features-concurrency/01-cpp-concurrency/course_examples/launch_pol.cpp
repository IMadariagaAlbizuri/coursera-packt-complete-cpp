#include <future>
#include <iostream>
#include <thread>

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
        auto sum = result.get()
        std::cout << sum << std::endl;
    }
}
