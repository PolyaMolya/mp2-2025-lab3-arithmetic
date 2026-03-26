#include "arithmetic.h"
#include <iostream>
#include <string>
#include <exception>

int main() {
    std::cout << "=== Постфикс-калькулятор ===\n";
    std::cout << "Введите выражение (или 'exit' для выхода):\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, line);

        if (line == "exit" || line == "quit")
            break;

        try {
            TPostfix expr(line);

            expr.tokenize();
            expr.validate();
            expr.toPostfix();

            std::cout << "Постфиксная запись: " << expr.getPostfixString() << "\n";

            double result = expr.calculate();
            std::cout << "Результат: " << result << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }

    std::cout << "Выход из программы.\n";
    return 0;
}