#include <iostream>
void Alloc(){
    int *p = (int*)malloc(sizeof(int));
    if(p!=nullptr){
        *p = 50;
        free(p);
    }
    //if(initialization; condition){}
    if(int *p = (int*)malloc(sizeof(int)); p!=nullptr){
        *p = 50;
        free(p)
    }else{
        //Where p will be nullptr
    }
}

void Write(std::string data){
    std::ofstream("file.txt");
    if(out){
        if(!data.empty()){
            std::cout << data;
        }else{
            std::cout << "No data to write";
        }
    }

    //With the new shorted version
    if(std::ofstream out{"file.txt"};!data.empty()){
        std::cout << data;
    }else{
        std::cout << "No data to write";
    }

    //Also the out variable will not be available outside the condition block.
}

coid UsingSwitch(int errorCode){
    switch ( std::ofstream out{"file.txt"}; errorCode)
    {
    case 0
        std::out << "Invalid parameter\n";
        break;
    case 1
        std::out << "Could not read from file\n";
        break;
    default:
        break;
    }
}
int main(){

}