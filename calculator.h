#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

class Calculator {
public:
    void setNumber1(double n);
    void setNumber2(double n);
    void setOperation(char op);
    double compute() const;


private:
    double num1 = 0.0;
    double num2 = 0.0;
    char operation = '+';

};

#endif