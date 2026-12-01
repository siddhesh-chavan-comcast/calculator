#include "calculator_operations.h"
#include <stdexcept>

int CalculatorOps::modulus(int a, int b) {
    if (b == 0) {
        throw std::invalid_argument("Modulus by zero");
    }
    return a % b;
}

int CalculatorOps::maxOfTwo(int a, int b) {
    return (a >= b) ? a : b;
}

int CalculatorOps::minOfTwo(int a, int b) {
    return (a <= b) ? a : b;
}

int CalculatorOps::absoluteValue(int a) {
    return (a < 0) ? -a : a;
}

bool CalculatorOps::isEven(int a) {
    return (a % 2) == 0;
}

long long CalculatorOps::factorial(int n) {
    if (n < 0) {
        throw std::invalid_argument("Factorial of negative number");
    }
    long long result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}
