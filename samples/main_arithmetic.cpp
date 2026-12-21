// реализация пользовательского приложения
#include "arithmetic.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <locale>

static double ReadValue(const std::string& name)
{
    std::string line;
    double value = 0;
    while (true)
    {
        std::cout << name << " = ";
        if (!std::getline(std::cin, line))
            throw std::runtime_error("ввод прерван\n");
        std::istringstream in(line);
        if (in >> value && in.eof())
            return value;
        std::cout << "Введите число (дробная часть через точку)\n";
    }
}
int main()
{
    setlocale(LC_CTYPE, "Russian");
    std::cout << "Вычисление арифметических выражений\n"
        << "Пустая строка - выход\n";

    std::string expression;
    while (std::cout << "\nВыражение: " &&
        std::getline(std::cin, expression) && !expression.empty())
    {
        try
        {
            TPostfix postfix(expression);
            std::cout << "Постфиксная запись: " << postfix.GetPostfix() << "\n";

            std::map<std::string, double> variables = postfix.GetVariables();
            std::map<std::string, double>::iterator it;
            for (it = variables.begin(); it != variables.end(); ++it)
                postfix.SetVariable(it->first, ReadValue(it->first));

            std::cout << "Результат: " << postfix.Calculate() << "\n";
        }
        catch (const std::exception& error)
        {
            std::cout << "Ошибка:\n" << error.what();
        }
    }
    return 0;
}
