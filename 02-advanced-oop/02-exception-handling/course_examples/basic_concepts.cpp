#include <iostream>
#include <memory>
#include <random>
/*
int ProccessRecord(int count){
    int *pArray = (int*)malloc(count * sizeof(int));
    if (pArray == nullptr){
        std::cerr << "Memory allocation failed!" << std::endl;
        return -1;
    } // With this it does not crash.
    //This is not a good way to handle errors in the program
    // Because the caller of the function does not know that the function failed to allocate memory.
    // We need to pass some information to the caller
    for (int i = 0; i < count; i++){
        pArray[i] = i;
    }
    free(pArray);
    return 0;
}

int main(){
    ProccessRecord(std::numeric_limits<int>::max());
    //It crashes beacause malloc can not allocate that much memory.
    return 0;
}
*/
//Thanks to exception handling we can make our code more robust and easier to maintain.

// Using exception handling, we can force the caller to check whether process records has 
//successfully executed or not.

class Test{
public:
    Test(){std::cout << "Test(): Acquiring resources" << std::endl;
    }
    ~Test(){std::cout << "Test(): Releasing resources" << std::endl;
    }
};

int ProccessRecord(int count){
    Test t; // This will be destroyed when the function exits, even if an exception is thrown.
    // This is called stack undwinding. It only works with local objects.
    Test *m = new Test(); // This will not be destroyed when the function exits, even if an exception is thrown.
    std::unique_ptr<Test> l(new Test()); // This will be destroyed when the function exits, even if an exception is thrown.
    if (count < 10){
        throw std::out_of_range("Count must be at least 10!"); // Throwing an exception to indicate invalid argument
    }
    int *p = new int[count]; 
    int *pArray = (int*)malloc(count * sizeof(int));
    if (pArray == nullptr){
        throw std::runtime_error("Memory allocation failed!"); // Throwing an exception to indicate memory allocation failure
    }
    for (int i = 0; i < count; i++){
        pArray[i] = i;
    }
    free(pArray);
    delete[] p; // Freeing the memory allocated for the array
    
    //Like this, the exceptions are handled in some occasions,
    //and the process keeps running, instead of crashing the program.
    std::default_random_engine eng;
    std::bernoulli_distribution dist;
    int errors{};
    for (int i=0; i<count; i++){
        try {
        std::cout << "Processing record #" << i << " ";
        if (!dist(eng)){
            ++errors;
            throw std::runtime_error("Failed to process record!"); // Throwing an exception to indicate record processing failure
        }
        std::cout << std::endl;
    }
        catch (std::runtime_error& e) {
            std::cout << "Error: " << e.what() << std::endl; // Catching the exception and handling it
            if (errors > 4) {
                std::runtime_error err("Too many errors!"); // Throwing an exception to indicate too many errors
                e = err; // Storing the exception to re-throw it later
                throw; // Re-throwing the exception
        }
    }
}

    return 0;
}

int main(){
    try {
        ProccessRecord(std::numeric_limits<int>::max());
    }  /*catch (const std::out_of_range& e) {
        std::cerr << "Error: " << e.what() << std::endl; // Catching the exception and handling it
    } catch (const std::runtime_error& e) {
        std::cerr << "Error: " << e.what() << std::endl; // Catching the exception and handling it
    } catch (const std::bad_alloc& e) {
        std::cerr << "Error: " << e.what() << std::endl; // Catching the exception and handling it
    } */
     catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl; // Catching any other standard exceptions
    } // This will catch all the exceptions derived from std::exception, including std::out_of_range, std::runtime_error, and std::bad_alloc.
    catch (...) {
        std::cerr << "An unknown error occurred." << std::endl; // Catching any other non-standard exceptions
    } //All catch block -> It can catch any exception, even those that are not documented.
    // However, it is not recommended to use this catch block as it can hide programming errors and make debugging difficult.
    return 0;
}