#pragma once
#include "Lexema.h"
#include "stack.h"

class ArithmeticExpression
{
private:
  LexemSet set; //Набор лексем
  Stack<Lexema*> opz; //Готовая обратная польская запись

  void ParseToLexems(const char* expression); //Парсит выражение в набор лексем
  void ToCorrectLexemSet(); //Проверяет корректность набора
  void ToOPZ(); //Переводит корректный набор лексем в ОПЗ
  void VarMap(); //Заполняет dict у переменных
  double RecurseCalc(Stack<Lexema*>& st);
public:
  ArithmeticExpression(const char* string)
  {
    ParseToLexems(string);
    ToCorrectLexemSet();
    ToOPZ();
    VarMap();
  }
  double Calculate(); //Вычисляет значение выражения
  VarTable dict; //Словарь введённых переменных, в паблик для удобства
};


