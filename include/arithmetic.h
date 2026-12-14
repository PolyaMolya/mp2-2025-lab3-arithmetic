// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#include "stack.h"
#include <string>
#include <map>
#include <iostream>
class TPostfix {
private:
    string infix;
    string postfix;
    map<char, int> priority;
    map<char, double> variables;
    void check();
    void perevod();
public:
    TPostfix(string userstring);
    string getinfix() const { return infix; }
    string getpostfix() const { return postfix; }
    void set_variable(char name, double val) { variables[name] = val; }
    const map<char, double>& get_variables() const noexcept{ return variables; }
    double result();
};
