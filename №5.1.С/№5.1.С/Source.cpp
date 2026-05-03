#include "Rational.h"
#include <iostream>

int main() {
    // Демонстрація ініціалізації літерним рядком 
    try {
        std::cout << "Initialization by string: ";
        RationalPublic rs("3/4");
        std::cout << rs << std::endl;
    }
    catch (const RationalException& e) {
        std::cerr << e.what() << std::endl;
    }

    // Передача за значенням (Стандартний виняток)
    try {
        RationalPublic r1;
        r1.SetB(0);
    }
    catch (std::invalid_argument e) {
        std::cout << "Caught by value: " << e.what() << std::endl;
    }

    //  Передача за посиланням (Нащадок)
    try {
        RationalPublic r2(10, 0);
    }
    catch (const RationalException& e) {
        std::cout << "Caught by reference: " << e.what() << std::endl;
    }

    // Передача за вказівником (Власний)
    try {
        RationalPublic a(1, 2), b(0, 1);
        div(a, b);
    }
    catch (CustomException* e) {
        std::cout << "Caught by pointer: " << e->what() << std::endl;
        delete e;
    }

    return 0;
}