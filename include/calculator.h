#pragma once

#include <stdexcept>

// Beginner-friendly calculator used as a demo source for coverage testing.
// L1 tests cover the first 8 functions; L2 tests cover the first 8 functions.
// The remaining functions (isEven, factorial) are intentionally
// left uncovered to keep coverage percentages below 100 % and make the
// L1/L2 threshold demonstration realistic.
class Calculator {
public:
    // --- covered by both L1 and L2 ---
    int add(int a, int b);
    int subtract(int a, int b);
    int multiply(int a, int b);
    int modulus(int a, int b);   // a % b, throws on b == 0
    int maxOfTwo(int a, int b);
    int minOfTwo(int a, int b);
    int divide(int a, int b);    // throws on b == 0

    // --- covered only by L2 ---
    int absoluteValue(int a);

    // --- NOT covered by L1 or L2 (left for demonstration) ---
    bool isEven(int a);
    long long factorial(int n);  // throws on n < 0
};
