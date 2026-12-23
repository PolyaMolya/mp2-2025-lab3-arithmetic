// реализация пользовательского приложения

#include "arithmetic.h"
#include <iostream>
#include <map>
#include <string>

int main() {
    //setlocale(LC_ALL, "Russian");

    std::string expr;
    std::cout << "Vvedite arifmeticheskoe vyrazhenie: ";
    std::getline(std::cin, expr);

    try {
        TArithmetic ar(expr);

        std::cout << "Postfiksnaya zapis: " << ar.GetPostfix() << "\n";

        std::map<char, double> values;
        for (char v : ar.GetOperands()) {
            double x;
            std::cout << "Znachenie peremennoy " << v << ": ";
            std::cin >> x;
            values[v] = x;
        }

        std::cout << "Rezultat: " << ar.Calculate(values) << "\n";
    }
    catch (const std::exception& e) {
        std::cout << "Oshibka: " << e.what() << "\n";
    }

    return 0;
}