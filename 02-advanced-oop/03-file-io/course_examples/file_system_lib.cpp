#include <iostream>

//The file system library -> It is not finalished. That why the directory name is experimental
#include <experimental\filesystem>

int main(){
    //Function an classes are in the std experimental namespace
    using namespace std::experimental::filesystem;
    path p{R"(e:/temp)"}; //It give useful information about the path
    if (p.has_filename()){
        std::cout << p.filename() << std::endl;
    }
    //You can break down the path into its individual components
    for (const auto &x: p){
        std::cout << x << std::endl;
    }
    //Warning -> The path class will not check if the directory exists or not.

    //Other class -> Helps to iterate the elements inside a path
    //You can get the content inside the files.
    directory_iterator beg{ p };
    directory_iterator end{};
    while (beg !=end){
        std::cout << *beg << std::endl;
        ++beg;
    }
    return 0;
}