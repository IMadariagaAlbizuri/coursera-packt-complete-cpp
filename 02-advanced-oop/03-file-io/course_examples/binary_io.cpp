#include <iostream>
#include <fstream>
#include <string>

struct Record{
    int id;
    char name[10];
};

void WriteRecord(Record *p){
    std::ofstream binstream{"record", std::ios::binary | std::ios::out};
    binstream.write((const char*)p, sizeof(Record));
}

Record GetRecord(){
    std::ifstream input{"record", std::ios::binary | std::ios::in};
    Record r;
    input.read((char*)&r, sizeof(Record));
    return r;
}
//The binary file contains not human readible format
int main(){
    std::ofstream textstream{"data"};
    textstream << 12345678;

    std::ofstream binstream{"binary", std::ios::binary | std::ios::out};
    int num{12345678};
    binstream.write((const char*)&num, sizeof(num));
    num = 0;
    binstream.close();
    std::ifstream input{"binary", std::ios::binary| std::ios::in};
    input.read((char*)&num, sizeof(num));
    std::cout << num << std::endl;
    Record r;
    r.id = 1001;
    strcpy_s(r.name,10, "Umar");
    WriteRecord(&r);

    Record r2 = GetRecord();
    std::cout << r2.id << std::endl;
    return 0;
}

//In text file it requieres more bytes -> Binary file are more efficient.
//We can read other kinds of data using binary i/o. -> Like the structre Record
//But in these cases, you must know the structure of the binary file to read it properly.