#pragma once
#include <iostream>

class Integer{
    int *m_pInt;
public:
    //Default Constructor
    Integer();

    //Parametrized Constructor
    Integer(int value);

    //Copy Constructor
    Integer(const Integer &obj);

    //Move Constructor
    Integer(Integer &&obj);

    int GetValue() const;
    void SetValue(int value);
    ~Integer();
};