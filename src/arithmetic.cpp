#include "../include/arithmetic.h"
#include "../include/Lexema.h"
#include <stdexcept>
#include "../include/stack.h"

namespace
{
bool IsVarPart(char c) { return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')); } 
bool IsDigit(char c) { return (c >= '0' && c <= '9'); }
bool IsSpace(char c) { return (c == ' ' || c == '\n'); }

Lexema* ParseNumber(const char* s, unsigned int& i)
{
  unsigned int integer = 0;
  while (IsDigit(s[i]))
  {
    integer = integer*10 + (s[i] - '0');
    i++;
  }
  if (s[i] == '.')
  {
    i++;
    if (!IsDigit(s[i])) { throw std::runtime_error(std::string("Неверный синтаксис: X.") + s[i] + " , после точки может стоять только число (переменная не считается)"); }
    unsigned int fractional = 0;
    unsigned int counter = 0; 
    while (IsDigit(s[i]))
    {
      fractional = fractional*10 + (s[i] - '0');
      counter++;
      i++;
    }
    double del = 1.0;
    for (unsigned int j = 0; j < counter; j++) { del = del*10; }
    double res = (double)integer + (double)fractional/del;
    if (s[i] == '.') { throw std::runtime_error("Не более одной точки в операнде!"); }
    else { return new FloatOperand(res); }
  }
  else
  {
    return new IntOperand(integer);
  }
}

Lexema* ParseVariable(const char* s, unsigned int& i)
{
  std::string var_name;
  while (IsVarPart(s[i]))
  {
    var_name+=s[i];
    i++;
  }
  return new Variable(var_name);
}



int GetTopPriority(Lexema* top)
{
  switch (top->GetType())
  {
    case LexemType::Operator: return static_cast<Operator*>(top)->GetPriority();
    case LexemType::OpenPar: return static_cast<OpenPar*>(top)->GetPriority();
    default: throw std::runtime_error("Стек хранит только операторы или открывающие скобки!");
  }
}

}


void ArithmeticExpression::ParseToLexems(const char* expression)
{
  for (unsigned int i = 0; expression[i] != '\0';)
  {
    if (IsSpace(expression[i])) { i++; continue; }
    if (IsDigit(expression[i]))
    {
      set.Add(ParseNumber(expression, i));
      continue;
    }
    if (IsVarPart(expression[i])) 
    {
      set.Add(ParseVariable(expression,i));
      continue;
    }
    switch (expression[i])
    {
      case '+': case '-': case '/': case ':': case '*': set.Add(new Operator(expression[i])); i++; break;
      case '(': set.Add(new OpenPar()); i++; break;
      case ')': set.Add(new ClosePar()); i++; break;
      default: throw std::runtime_error(std::string("Неизвестный символ '") + expression[i] + "' !");
    }
  }
}

void ArithmeticExpression::ToCorrectLexemSet()
{
  if (set.GetSize() == 0)
    throw std::runtime_error("Выражение пусто!");

  unsigned int size = set.GetSize();

  LexemType first = set.GetLexem(0)->GetType();
  if (first == LexemType::Operator || first == LexemType::ClosePar)
    throw std::runtime_error("Ошибка в первой лексеме: ожидается операнд или '(', а не " + set.GetLexem(0)->ToString());

  for (unsigned int i = 1; i < size; i++)
  {
    LexemType prev = set.GetLexem(i-1)->GetType();
    LexemType curr = set.GetLexem(i)->GetType();

    switch (prev)
    {
      case LexemType::IntOperand:
      case LexemType::FloatOperand:
      case LexemType::Variable:
        if (curr != LexemType::Operator && curr != LexemType::ClosePar)
          throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": ожидается оператор или ')', а не " + set.GetLexem(i)->ToString());
        break;

      case LexemType::Operator:
        if (curr != LexemType::IntOperand && curr != LexemType::FloatOperand
        && curr != LexemType::OpenPar && curr != LexemType::Variable)
          throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": ожидается операнд или '(', а не " + set.GetLexem(i)->ToString());
        break;

      case LexemType::OpenPar:
        if (curr != LexemType::IntOperand && curr != LexemType::FloatOperand
        && curr != LexemType::OpenPar && curr != LexemType::Variable)
          throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": ожидается операнд или '(', а не " + set.GetLexem(i)->ToString());
        break;

      case LexemType::ClosePar:
        if (curr != LexemType::ClosePar && curr != LexemType::Operator)
          throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": ожидается оператор или ')', а не " + set.GetLexem(i)->ToString());
        break;

      default:
        throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": неизвестный LexemeType"); //Недостижим
    }
  }
  LexemType last = set.GetLexem(size-1)->GetType();
  if (last == LexemType::Operator || last == LexemType::OpenPar)
    throw std::runtime_error("Ошибка в последней лексеме: ожидается операнд или ')', а не " + set.GetLexem(size-1)->ToString());



  int balance = 0;
  for (unsigned int i = 0; i < size; i++)
  {
    LexemType t = set.GetLexem(i)->GetType();
    if (t == LexemType::OpenPar)  balance++;
    if (t == LexemType::ClosePar) balance--;
    if (balance < 0)
      throw std::runtime_error("Ошибка в лексеме " + std::to_string(i+1) + ": лишняя ')', нет совпадений с '('");
  }
  if (balance > 0)
    throw std::runtime_error("Ошибка: потеряно закрывающих скобок: " + std::to_string(balance));
}

void ArithmeticExpression::ToOPZ()
{
  Stack<Lexema*> operators;
  for (unsigned int i = 0; i < set.GetSize(); i++)
  {
    Lexema* c = set.GetLexem(i);
    switch (c->GetType())
    {
      case LexemType::IntOperand: case LexemType::FloatOperand: case LexemType::Variable: opz.Push(c); break;

      case LexemType::OpenPar: operators.Push(c); break;

      case LexemType::Operator: 
      {
        Operator* op = static_cast<Operator*>(c);
        int op_priority = op->GetPriority();

        while ((!operators.IsEmpty())) 
        {
          Lexema* top = operators.ShowTop();
          int top_priority = GetTopPriority(top);

          if (top_priority >= op_priority) { opz.Push(operators.Pop()); }
          else { break; }
        }

        operators.Push(op);
      }
      break;

      case LexemType::ClosePar:
      while (operators.ShowTop()->GetType() != LexemType::OpenPar) { opz.Push(operators.Pop()); }
      operators.Pop();
      break;

      default: { throw std::runtime_error("Неизвестный LexemType!"); }
    }
  }
  while (!(operators.IsEmpty())) { opz.Push(operators.Pop()); }
}

void ArithmeticExpression::VarMap()
{
  for (unsigned int i = 0; i < set.GetSize(); i++)
  {
    if (set.GetLexem(i)->GetType() == LexemType::Variable)
    {
      Variable* var = static_cast<Variable*>(set.GetLexem(i));
      dict.Set(var->GetName(), 0.0);
    }
  }
}

double ArithmeticExpression::RecurseCalc(Stack<Lexema*>& st) 
{
  if (st.IsEmpty()) { throw std::runtime_error("Неверная OPZ!"); }
  
  Lexema* lex = st.Pop();
  LexemType type = lex->GetType(); 

  if (type == LexemType::IntOperand) { return static_cast<IntOperand*>(lex)->val; }
  if (type == LexemType::FloatOperand) { return static_cast<FloatOperand*>(lex)->val; }
  if (type == LexemType::Variable)
  {
    Variable* tmp = static_cast<Variable*>(lex);
    return dict.GetValue(tmp->GetName());
  }

  if (type == LexemType::Operator)
  {
    Operator* op = static_cast<Operator*>(lex);
    double right = RecurseCalc(st);
    double left = RecurseCalc(st);

    return op->Execute(left, right);
  }
  throw std::runtime_error("Неверная лексема в OPZ" + lex->ToString());
}

double ArithmeticExpression::Calculate()
{
  Stack<Lexema*> new_st = opz;
  return RecurseCalc(new_st);
}


