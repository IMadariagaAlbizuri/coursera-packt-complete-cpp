#include <iostream>

class Distance{
    long double m_Kilometers;
public:
    Distance(long double km) :m_Kilometers(km){

    }
    long double GetKm() const {
        return m_Kilometers;
    }
    void SetKm(long double val){
        m_Kilometers = val;
    }
};

//What if we want to use the distance in miles instead of km?
//We need to tranform it to km
Distance operator""_mi(long double val){
    return Distance{ val * 1.6};
}

Distance operator""_meters(long double val){
    return Distance(val /1000);
}
int main(){
    Distance dist{32.0_mi};
    Distance d2{7123.0_meters};
    std::cout << d2.GetKm() << std::endl;
    return 0;
}