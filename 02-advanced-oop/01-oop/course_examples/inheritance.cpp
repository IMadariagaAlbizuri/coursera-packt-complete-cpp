#include <iostream>

class Animal{
public:
    void Eat(){
        std::cout << "Animal is eating" << std::endl;
    }
    void Run(){
        std::cout << "Animal is running" << std::endl;
    }
    void Speak(){
        std::cout << "Animal is speaking" << std::endl;
    }
};

class Dog : public Animal{
public:
    void Eat(){
        std::cout << "Dog is eating" << std::endl;
    }
    void Speak(){
        std::cout << "Dog is barking" << std::endl;
    }
};

int main(){
    Dog dog;
    dog.Eat();
    dog.Run();
    dog.Speak();

    return 0;
}