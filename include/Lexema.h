#pragma once

#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

enum class LexemType
{
  Operator,
  IntOperand,
  FloatOperand,
  OpenPar,
  ClosePar,
  Variable,
};

class Lexema 
{
protected:
  LexemType type;
  Lexema(LexemType _type): type(_type) {}
public:
  virtual std::string ToString() const = 0;
  virtual ~Lexema() = default;
  LexemType GetType() const { return type; }
};

class LexemSet
{
private:
  unsigned int size = 0;
  unsigned int capacity = 0;
  Lexema** data = nullptr;
public:
  LexemSet(): size(0), capacity(0), data(nullptr) {}

  ~LexemSet()
  {
    for (unsigned int i = 0; i < size; i++) { delete data[i]; }
    delete[] data; 
  }

  LexemSet(const LexemSet&) = delete;
  LexemSet& operator=(const LexemSet&) = delete;

  void Add(Lexema* lexem)
  {
    if (size == capacity)
    {
      unsigned int new_capacity = capacity ? capacity * 2 : 1;
      Lexema** new_data = new Lexema*[new_capacity]; 
      for (unsigned int i = 0; i < size; i++) { new_data[i] = data[i]; } 
      delete[] data;
      data = new_data;
      capacity = new_capacity;
    }
    data[size++] = lexem;
  }

  Lexema* GetLexem(unsigned int index) const { return data[index]; }
  unsigned int GetSize() const { return size; }
};

class Operator : public Lexema
{
public:
  char symbol;
  Operator(char _symbol): Lexema(LexemType::Operator), symbol(_symbol) {}
  std::string ToString() const override { return std::string(1, symbol); }
  int GetPriority() const 
  {
    switch (symbol)
    {
      case '+': case '-': return 1;
      case '/': case ':': case '*': return 2;
      default: return -1;
    }
  }
  double Execute(double left, double right) const
  {
    switch (symbol)
    {
      case '+': return left + right;
      case '-': return left - right;
      case '*': return left * right;
      case '/': case ':': 
      if (std::abs(right) <= 1.0e-14) { throw std::runtime_error("Деление на ноль не поддерживается!"); }
      else { return left / right; }
      default: throw std::runtime_error("Неизвестный символ!");
    }
  }
};

class IntOperand : public Lexema
{
public:
  unsigned int val;
  IntOperand(unsigned int _val): Lexema(LexemType::IntOperand), val(_val) {}
  std::string ToString() const override { return std::to_string(val); }
};

class FloatOperand : public Lexema
{
public:
  double val;
  FloatOperand(double _val): Lexema(LexemType::FloatOperand), val(_val) {}
  std::string ToString() const override { return std::to_string(val); }
};

class OpenPar : public Lexema
{
public:
  OpenPar(): Lexema(LexemType::OpenPar) {}
  std::string ToString() const override { return "("; }
  int GetPriority() const { return 0; }
};

class ClosePar : public Lexema
{
public:
  ClosePar(): Lexema(LexemType::ClosePar) {}
  std::string ToString() const override { return ")"; }
};

struct Var //Переменная
{
  std::string name;
  double val = 0.0;
};

struct VarTable //Словарь переменных
{
  std::vector<Var> variables;

  void Set(const std::string& name_, double val_)
  {
    for (size_t i = 0; i < variables.size(); i++)
    {
      if (variables[i].name == name_) { variables[i].val = val_; return; }
    }
    variables.push_back({name_, val_});
  }

  double GetValue(const std::string& name_) const
  {
    for (size_t i = 0; i < variables.size(); i++)
    {
      if (variables[i].name == name_) { return variables[i].val; }
    }
    throw std::runtime_error("Нет значения для " + name_);
  }
  int GetSize() { return variables.size(); }
};

class Variable : public Lexema
{
public:
  Var var;

  Variable(const std::string& name_): Lexema(LexemType::Variable)
  {
    var.name = name_;
    var.val = 0.0;
  }
  const std::string& GetName() const { return var.name; }
  std::string ToString() const override { return var.name; }
};






