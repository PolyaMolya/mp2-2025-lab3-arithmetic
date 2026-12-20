#include "../include/arithmetic.h"
#include <exception>
#include <iostream>
#include <string>
#include <limits>

int main()
{
  std::string expression;
  do
  {
    std::cout << "Введите арифметическое выражение ('exit', чтобы выйти)\n";

    if (!std::getline(std::cin, expression)) break;
    if (expression == "exit") break;
    if (expression.empty()) continue;

    try
    {
      ArithmeticExpression expr(expression.c_str());
      for (int i = 0; i < expr.dict.GetSize(); i++)
      {
        double var_val = 0.0;
        std::string var_name = expr.dict.variables[i].name;
        std::cout << "Введите значение переменной " << var_name << " : ";
        std::cin >> var_val;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        expr.dict.Set(var_name, var_val);
      }
      double result = expr.Calculate();
      std::cout << "Ответ: " << expression << " = " << result << "\n";
    }
    catch (const std::exception& e)
    {
      std::cerr << "Ошибка: " << e.what() << '\n';
    }
  }
  while (true);
  return 0;
}
