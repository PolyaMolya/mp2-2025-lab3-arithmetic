// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include "stack.h"
#include <iostream>
#include <cctype>
#include <map>
#include <string>
#include <stdexcept>

class Postfix {
private:
    static std::map<char, int> priority;

    static bool isoperator(char op);

    static bool unary_operator(char op) noexcept;

    static std::string erase_spaces(const std::string& str);

    void validate(const std::string& str);

    std::string input, postfix;

    std::map<char, double> variables;

public:
    Postfix(const std::string& input);

    std::string get_postfix() const noexcept;

    std::string to_postfix(const std::string& infix);

    double calculate();

    static size_t factorial(int x);

    void set_variable(char name, double value);

    void set_variables(const std::map<char, double>& vars);

    const std::map<char, double>& get_variables() const noexcept { return variables; }
};

#endif 