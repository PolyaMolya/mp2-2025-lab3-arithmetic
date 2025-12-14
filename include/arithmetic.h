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

public:
    Postfix(const std::string& input);

    std::string get_postfix() const noexcept;

    std::string to_postfix(const std::string& infix);

    double calculate() const;

    static size_t factorial(int x);

};





#endif 