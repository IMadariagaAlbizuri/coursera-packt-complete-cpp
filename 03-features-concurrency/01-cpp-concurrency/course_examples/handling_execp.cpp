#include <future>
#include <iostream>
#include <thread>

int Operation(std::promise<int> & data){
    using namespace std::chrono_literals;
    auto f = data.get_future(); 
    try{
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
    }catch(std::exception &ex){
        std::cout << "[Task] Exception:" << ex.what() << std::endl;
    }
}

int main(){
    using namespace std::chrono_literals;
    std::promise<int> data;
    std::future<int> result = std::async(std::launch::async, Operation, std::ref(data));
    std::this_thread::sleep_for(1s);
    std::cout << "main() Setting the data in promise...\n";
    try{
        throw std::runtime_error("Data not available");
        data.set_value(10);
        if(result.valid()){
            auto sum = result.get()
            std::cout << sum << std::endl;
        }
    }catch(std::exception &ex){
        //We need to create an exception pointer -> It is like a shared pointer to share between threads
        //An we need to set it on the promise
        data.set_exception(std::make_exception_ptr(ex));
    }
}

//The opposite is possible -> Throw an execption on the thread so it propagates to the main thread
// All we have to do, is simply throw an exception in the task and an that exception will be then thrown
// by the get method in the main thread.

//We do not have to create an exception pointer inside the task, that is created automatically by the runtime.