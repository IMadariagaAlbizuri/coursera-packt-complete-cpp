#include <future>
#include <iostream>
#include <thread>

int Operation(std::promise<int> & data){
    using namespace std::chrono_literals;
    auto f = data.get_future(); //Now we get the future
    std::cout << "[Taks] Waitting for count\n";
    auto count = f.get();
    std::cout << "[Task] Count acquired\n";
    int sum{}; 
    for(inti = 0; i< count; ++i){
        sum += 1;
        std::cout << ".";
        std::this_thread::sleep_for(300ms);
    }
    return sum;
}

int main(){
    using namespace std::chrono_literals;
    std::promise<int> data;
    std::future<int> result = std::async(std::launch::async, Operation, std::ref(data));
    std::this_thread::sleep_for(1s);
    std::cout << "main() Setting the data in promise...\n";
    data.set_value(10);
    if(result.valid()){
        auto sum = result.get()
        std::cout << sum << std::endl;
    }
}

//You can only pass the promise as reference 