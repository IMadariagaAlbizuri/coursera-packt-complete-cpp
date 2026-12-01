#include <iostream>
#include <thread>
#include <future>

void Downloader(){
    using namespace std::chrono_literals;
    for (int i = 0; i<100; ++i){
        std::cout << ".";
        std::this_thread::sleep_for(1s); //std::chrono::seconds(1) but using literal s
    }
}
int main(){
    std::future<void> result = std::async(Downloader);
    std::cout << "main() threading continues execution...\n";
    result.get();
}