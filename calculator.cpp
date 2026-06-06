#include "calculator.h"
#include <stdexcept>


void Calculator::setNumber1(double n) { num1 = n; }
void Calculator::setNumber2(double n) { num2 = n;}
void Calculator::setOperation(char op) { operation = op; }

double Calculator::compute() const {
    switch (operation) {
        case '+':
            return num1 + num2;
        case '-':
            return  num1 - num2;
        case '*':
            return  num1 * num2;
        case '/':
            if (num2 == 0.0) throw std::runtime_error("Division by zero!");
            return num1 / num2;
        default:
            throw std::runtime_error("Invalid operation");
    }
}





