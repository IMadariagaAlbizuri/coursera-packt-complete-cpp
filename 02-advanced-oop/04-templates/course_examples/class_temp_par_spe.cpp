//Class Templates Partial Specialization
//We specialize some of the template parameters in a class

//Difference between explicit specialization and partial specialization

// In explict all the parameters are specialized. But in partial specialization only some.

#include <iostream>
#include <vector>

template<typename T, int columns>
class PrettyPrinter{
    T *m_pData;
public:
    PrettyPrinter(T *data) :m_pData(data){}
    void Print(){
        std::cout << "Columns" << columns << std::endl;
        std::cout << "{" << *m_pData << "}" << std::endl;
    }
    T * GetData(){
        return m_pData;
    }
};

template<typename T>
class PrettyPrinter<T, 80>{
        T *m_pData;
public:
    PrettyPrinter(T *data) :m_pData(data){}
    void Print(){
        std::cout << "Columns 80" << std::endl;
        std::cout << "{" << *m_pData << "}" << std::endl;
    }
    T * GetData(){
        return m_pData;
    }
};

template<typename T>
class SmartPointer{
    T *m_ptr;
public:
    SmartPointer(T *ptr) : m_ptr(ptr){}
    T * operator ->(){
        return m_ptr;
    }
    T & operator *(){
        return *m_ptr;
    }
    ~SmartPointer(){
        delete m_ptr;
    }
};

//If it uses an array
template<typename T>
class SmartPointer<T[]>{
    T *m_ptr;
public:
    SmartPointer(T *ptr) : m_ptr(ptr){}
    T & operator[](int index){
        return m_ptr[index];
    }
    ~SmartPointer(){
        delete[] m_ptr;
    }
};

int main(){
    int data = 800;
    PrettyPrinter<int, 40> p{&data};
    p.Print();
    SmartPointer<int> s1{new int(3)};
    std::cout << *s1 << std::endl;
    SmartPointer<int[]> s2{new int[5]};
    s2[0]=5;
    return 0;
}
