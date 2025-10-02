#include "include/Hex.h"
#include <iostream>

int main() {
    try {
        Hex num1("1A3");
        Hex num2("F4");
        Hex num3(255);

        std::cout << "num1: "; num1.print();
        std::cout << "num2: "; num2.print();
        std::cout << "num3: "; num3.print();
        
        std::cout << "sum: "; num1.add(num2).print();
        std::cout << "diff: "; num1.subtract(num2).print();
        
        std::cout << "num1 == num2: " << (num1.equals(num2) ? "yes" : "no") << std::endl;
        std::cout << "num1 < num2: " << (num1.less(num2) ? "yes" : "no") << std::endl;
        std::cout << "num1 > num2: " << (num1.greater(num2) ? "yes" : "no") << std::endl;

    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}