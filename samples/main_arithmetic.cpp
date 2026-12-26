#include "arithmetic.h"
#include <iostream>

int main() {
    try {
        TPostfix expr;
        std::cout << "Enter expression:\n";
        std::cin >> expr;

        auto t = expr.prepare();
        auto t1 = expr.get_list_of_variables(t);
        std::cout << "enter the variables:\n";
        for (auto i : t1) {
            std::cout << i << " = ";
            std::string x;
            std::cin >> x;
            expr.set_variable(i, x);

        }
        std::cout << "answer is: " << expr.calculate();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}