#include <iostream>

template<typename T, int size>
class Stack{
    T m_Buffer[size];
    int m_Top{-1};
public:
    void Push(const T &elem){
        m_Buffer[++m_Top] = elem;
    }
    void Pop();
    const T& Top() const{
        return m_Buffer[m_Top];
    }
    bool IsEmpty(){
        return m_Top==-1;
    }
    //Factory method -> Creates instance of the class
    static Stack Create(){
        return Stack<T, size>();
    } // This MUST BE INSIDE the Class
};

template<typename T, int size>
void Stack<T,size>::Pop(){
    --m_Top;
}
//To create classes that should be able to handle different types
int main(){
    Stack<int, 10> s = Stack <int, 10>::Create();
    s.Push(3);
    s.Push(1);
    s.Push(6);
    s.Push(9);
    while (!s.IsEmpty()){
        std::cout << s.Top() << " ";
        s.Pop();
    }
    return 0;
}