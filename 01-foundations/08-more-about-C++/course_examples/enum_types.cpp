#include <iostream> 

/*
enum Color { RED, GREEN, BLUE };

void FillColor(Color color) {
    // Fill the background with some color
    if (color == RED){
        // Paint with red color
        std::cout << "RED" << std::endl;
    }
    else if (color == GREEN){
        //Paint with green color
        std::cout << "GREEN" << std::endl;
    } 
    else if (color == BLUE){
        //Paint with green color
        std::cout << "BLUE" << std::endl;
    } 

} */

//enum TrafficLight{RED, GREEN, YELLOW} -> COMPALISON ERROR. -> Must define a scope enum.

//to use the scope enum, we need to define it as a class
enum class Color { RED, GREEN, BLUE };

void FillColor(Color color) {
    // Fill the background with some color
    if (color == Color::RED){
        // Paint with red color
        std::cout << "RED" << std::endl;
    }
    else if (color == Color::GREEN){
        //Paint with green color
        std::cout << "GREEN" << std::endl;
    } 
    else if (color == Color::BLUE){
        //Paint with green color
        std::cout << "BLUE" << std::endl;
    } 

} 

enum class TrafficLight : char{RED = 'c', GREEN, YELOW};

int main() {
    Color c = Color::RED;
    FillColor(c);
    FillColor(Color::GREEN);
    //FillColor(5); We can not pass an integer to this function
    //The only way, is by using static cast
    FillColor(static_cast<Color>(2));
    return 0;
}