// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#pragma once
#include "stack.h"
#include <string>
#include <map>

using namespace std;

class TPostfix {
private:
    string infix;
    string postfix;
    map<char, int> priority;
    map<char, double> variables;

    void check();
    void convert();

public:
    TPostfix(const string& expr);

    string getInfix() const { return infix; }
    string getPostfix() const { return postfix; }
    const map<char, double>& getVariables() const { return variables; }
    void setVariable(char name, double value) { variables[name] = value; }
    double calculate();
};
