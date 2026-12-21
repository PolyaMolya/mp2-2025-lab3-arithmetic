#include "../include/arithmetic.h"
#include <exception>
#include <iostream>
#include <string>

int main()
{
  std::string expression;
  do
  {
    printf("Введите арифметическое выражение ('exit', чтобы выйти)\n");

    if (!std::getline(std::cin, expression)) break;
    if (expression == "exit") break;
    if (expression.empty()) continue;

    try
    {
      ArithmeticExpression expr(expression.c_str());
      printf("Ответ: %lf\n", expr.Calculate());
    }
    catch (const std::exception& e)
    {
      std::cerr << "Error: " << e.what() << '\n';
    }
  }
  while (true);
  return 0;
}
