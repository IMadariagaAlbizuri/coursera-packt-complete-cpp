#include <iostream>
#include <sstream>

int main(){
    int a{5}, b{6};
    int sum = a+b;
    std::cout << "Sum of " << a << " & " << b << " is : " << sum << std::endl;
    // What if we want to display it on a text box

    /*This wont work -> std::string output = "Sum of " + a + " & " + b + " is " + sum; 
    We need the string stream
    They are 3 string classes, with they respective appropiate overloaded operators 
    for inserting pr extracting characters from a stream*/
    std::stringstream ss; //Provides both insertion and extraction operators.
    std::istringstream is; //Provides only extraction operator
    std::ostringstream os; //Provides only insertion operator

    ss << "Sum of " << a << " & " << b << " is : " << sum << std::endl;
    std::string s = ss.str();
    //ss.str(""); //The str overloaded function is to access the internal content of the buffer
    //It lets the user to insert and extracts the content on the sting
    std::cout << s << std::endl;
    //Convert some primitives into string objects;
    ss << sum;
    auto ssum = ss.str(); // The same output -> std::to_string(sum) -> Conversion for all primitives types
    std::cout << ssum << std::endl;
    //We can convert string into number or equivalent types
    std::string data = "12 89 21";
    int l;
    std::stringstream mm;
    mm.str(data);
    while (mm >> l) {
        std::cout << l << std::endl;
    }
    int x = std::stoi("54");
    return 0;
}