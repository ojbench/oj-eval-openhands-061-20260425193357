
#include "complex.hpp"
#include <iostream>

int main() {
    // Test 1: Constructors
    sjtu::complex z; // Default constructor
    std::cout << "z = " << z << std::endl;
    
    sjtu::complex z1 = 1; // Single value constructor
    std::cout << "z1 = " << z1 << std::endl;
    
    sjtu::complex z2(2.22, 3.33); // Two value constructor
    std::cout << "z2 = " << z2 << std::endl;
    
    // Test 2: Copy constructor and assignment
    sjtu::complex x;
    sjtu::complex y = x;
    std::cout << "x = " << x << ", y = " << y << std::endl;
    
    x = y = 2;
    std::cout << "x = " << x << ", y = " << y << std::endl;
    
    // Test 3: Access real and imaginary parts
    sjtu::complex z3(1, 2);
    std::cout << "z3.real() = " << z3.real() << ", z3.imag() = " << z3.imag() << std::endl;
    
    z3.real() = 3;
    z3.imag() = 4;
    std::cout << "After modification: z3 = " << z3 << std::endl;
    
    // Test 4: Comparison
    sjtu::complex a = 1, b = 2, c = 2;
    std::cout << "a == b: " << (a == b) << std::endl;
    std::cout << "b == c: " << (b == c) << std::endl;
    
    // Test 5: Unary operators
    sjtu::complex d(1, 2);
    std::cout << "d = " << d << std::endl;
    std::cout << "-d = " << (-d) << std::endl;
    std::cout << "~d = " << (~d) << std::endl;
    
    // Test 6: Binary operators
    sjtu::complex e(1, 2), f(3, 4);
    std::cout << "e + f = " << (e + f) << std::endl;
    std::cout << "e - f = " << (e - f) << std::endl;
    std::cout << "e * f = " << (e * f) << std::endl;
    
    // Test 7: Division and exception handling
    sjtu::complex g = 1, h = 0;
    try {
        g /= h;
    } catch(const std::exception &err) {
        std::cout << "Exception: " << err.what() << std::endl;
    }
    
    // Test 8: Type conversion
    sjtu::complex i; // zero
    if (i) {
        std::cout << "i is not zero!" << std::endl;
    } else {
        std::cout << "i is zero!" << std::endl;
    }
    
    sjtu::complex j(1, 1);
    if (j) {
        std::cout << "j is not zero!" << std::endl;
    } else {
        std::cout << "j is zero!" << std::endl;
    }
    
    return 0;
}
