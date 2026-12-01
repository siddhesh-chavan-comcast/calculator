// L1 tests cover the calculator behaviors exercised by the regression backlog,
// including the previously untested parity and factorial edge cases.
#include "calculator.h"
#include "calculator_operations.h"
#include <cassert>
#include <climits>
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    Calculator calc;
    CalculatorOps calcOps;

    // add
    assert(calc.add(2, 3) == 5);
    assert(calc.add(-1, 1) == 0);
    assert(calc.add(1'000'000, 2'000'000) == 3'000'000);
    assert(calc.add(0, 1) == 1);
    assert(calc.add(0, -7) == -7);
    assert(calc.add(INT_MAX, 0) == INT_MAX);
    assert(calc.add(0, INT_MIN) == INT_MIN);

    // subtract
    assert(calc.subtract(10, 4) == 6);
    assert(calc.subtract(0, 5) == -5);
    assert(calc.subtract(4, 10) == -6);
    assert(calc.subtract(-2'000'000, -1'000'000) == -1'000'000);

    // multiply
    assert(calc.multiply(3, 4) == 12);
    assert(calc.multiply(-2, 5) == -10);
    assert(calc.multiply(123, 0) == 0);
    assert(calc.multiply(5, 0) == 0);
    {
        const int product = calc.multiply(1'000'000, 3'000);
        assert(product != 3'000'000'000LL);
    }

    // modulus (including the exception branch)
    assert(calcOps.modulus(10, 3) == 1);
    try {
        calcOps.modulus(42, 0);
        assert(false && "Expected exception not thrown");
    } catch (const std::invalid_argument& e) {
        assert(std::string(e.what()) == "Modulus by zero");
    }

    // maxOfTwo
    assert(calcOps.maxOfTwo(5, 3) == 5);
    assert(calcOps.maxOfTwo(2, 9) == 9);
    assert(calcOps.maxOfTwo(4, 4) == 4);

    // minOfTwo
    assert(calcOps.minOfTwo(5, 3) == 3);
    assert(calcOps.minOfTwo(2, 9) == 2);
    assert(calcOps.minOfTwo(4, 4) == 4);

    // divide (including the exception branch)
    assert(calc.divide(10, 2) == 5);
    assert(calc.divide(-6, 3) == -2);
    assert(calc.divide(20, 5) == 4);
    assert(calc.divide(-15, 3) == -5);
    assert(calc.divide(15, -3) == -5);
    try {
        calc.divide(10, 0);
        assert(false && "Expected exception not thrown");
    } catch (const std::invalid_argument& e) {
        assert(std::string(e.what()) == "Division by zero");
    }

    // absoluteValue
    assert(calcOps.absoluteValue(7) == 7);
    assert(calcOps.absoluteValue(-4) == 4);
    assert(calcOps.absoluteValue(0) == 0);
    assert(calcOps.absoluteValue(-123456789) == 123456789);

    // isEven
    assert(calcOps.isEven(-4));
    assert(!calcOps.isEven(-3));
    assert(calcOps.isEven(0));
    assert(!calcOps.isEven(7));
    assert(calcOps.isEven(8));

    // factorial edge cases and overflow risk
    assert(calcOps.factorial(0) == 1);
    try {
        calcOps.factorial(-5);
        assert(false && "Expected exception not thrown");
    } catch (const std::invalid_argument& e) {
        assert(std::string(e.what()) == "Factorial of negative number");
    }
    assert(calcOps.factorial(20) == 2432902008176640000LL);
    {
        const long long value = calcOps.factorial(21);
        const long double expected21 = 51090942171709440000.0L;
        assert(static_cast<long double>(value) != expected21);
    }

    return 0;
}
