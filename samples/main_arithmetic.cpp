// реализация пользовательского приложения

#include "arithmetic.h"
#include <iostream>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string expr;
    cout << "Поддерживаемые операции: +, -, *, / и унарный минус" << endl;
    cout << "Введите выражение: ";
    getline(cin, expr);

    try {
        TPostfix p(expr);
        cout << "Постфиксная запись: " << p.getPostfix() << endl;

        for (auto& var : p.getVariables()) {
            double value;
            cout << "Введите значение " << var.first << ": ";
            cin >> value;
            p.setVariable(var.first, value);
        }

        cout << "Результат: " << p.calculate() << endl;
    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}
