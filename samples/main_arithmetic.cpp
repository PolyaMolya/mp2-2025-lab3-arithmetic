// реализация пользовательского приложения
// вычисление арифметических выражений с проверкой корректности.

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "arithmetic.h"

// Читает вещественное число; при неверном вводе просит повторить.
static bool ReadValue(const std::string& name, double& value)
{
    std::string line;
    while (true)
    {
        std::cout << "  " << name << " = ";
        if (!std::getline(std::cin, line))
            return false;

        std::istringstream is(line);
        std::string rest;
        if (is >> value && !(is >> rest))
            return true;
        std::cout << "  Not a number, try again." << std::endl;
    }
}

int main()
{
    std::cout << "Arithmetic expression calculator" << std::endl;
    std::cout << "Operations: + - * /, brackets, unary minus (at the start or after '(')" << std::endl;
    std::cout << "Functions: sin cos tan ln exp sqrt abs; variables are allowed" << std::endl;
    std::cout << "Empty line or 'exit' - quit." << std::endl;

    std::string line;
    while (true)
    {
        std::cout << std::endl << "Expression: ";
        if (!std::getline(std::cin, line) || line == "exit" || line.find_first_not_of(" \t\r") == std::string::npos)
            break;

        TPostfix expr(line);

        if (!expr.IsCorrect())
        {
            const std::vector<TError>& errors = expr.GetErrors();
            std::cout << "Incorrect expression, errors found: " << errors.size() << std::endl;
            for (size_t i = 0; i < errors.size(); i++)
            {
                // выводим выражение и указатель на позицию ошибки
                std::cout << "  position " << errors[i].pos + 1 << ": " << errors[i].message << std::endl;
                std::cout << "    " << line << std::endl;
                std::cout << "    " << std::string(errors[i].pos, ' ') << "^" << std::endl;
            }
            continue;
        }

        std::cout << "Postfix form: " << expr.GetPostfix() << std::endl;

        TPostfix::TVariables vars;
        std::vector<std::string> names = expr.GetVariables();
        bool inputOk = true;
        if (!names.empty())
            std::cout << "Enter values of variables:" << std::endl;
        for (size_t i = 0; i < names.size() && inputOk; i++)
        {
            double value = 0;
            inputOk = ReadValue(names[i], value);
            vars[names[i]] = value;
        }
        if (!inputOk)
            break;

        try
        {
            std::cout << "Result: " << expr.Calculate(vars) << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cout << "Calculation error: " << e.what() << std::endl;
        }
    }

    return 0;
}
