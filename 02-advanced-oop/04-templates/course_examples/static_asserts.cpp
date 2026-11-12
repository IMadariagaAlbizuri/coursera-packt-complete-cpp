#include <iostream>
//We want to know if the code is going to be compile using 32 bit mode
int main(){
    /*if(sizeof(void *) !=4){
        std::cout << "Not 32-bit mode\n";
        return 0;
    }else{
        //Alright 
    }*/


    //Problem, it is compared at run-time, not compile-time
    //We want to prevent its compilation -> Use static_assert

    static_assert(sizeof(void*)==4, "Compile in 32-bit mode only");
    if(sizeof(void *) != 4){
        std::cout << "Not 32-bit mode";
        return 0;
    }else{
        //Alright
    }
}