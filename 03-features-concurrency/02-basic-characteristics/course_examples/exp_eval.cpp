#include <iostream>

class EvaluationOrder{
public: 
    EvaluationOrder& First(int) {
        std::cout << __FUNCSIG__ << std::endl;
        return *this;
    }
    EvaluationOrder& Second(int) {
        std::cout << __FUNCSIG__ << std::endl;
        return *this;
    }
};

int FirstSubExpression() {
    std::cout << __FUNCSIG__ << std::endl;
    return 0;
}

int SecondSubExpression() {
    std::cout << __FUNCSIG__ << std::endl;
    return 0;
}

int main() {
    EvaluationOrder order;
    order.First(FirstSubExpression()).Second(SecondSubExpression());
    return 0;
}

// To see the order of evaluation, run this program.
//To determinate the order of invocation
//There is no interleaving of the evaluation order.
