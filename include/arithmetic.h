// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include "stack.h"
#include <string>
#include <map>
#include <stdexcept>
#include <cctype>
using namespace std;

class TPostfix {
private:
    string infix;
    string postfix;
    map<char, double> variables;
    void check();
    void perevod();
    static bool isoper(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }
    static bool isletter(char c) {
        return isalpha((unsigned char)c) != 0;
    }
    static bool isnumber(char c) {
        return isdigit((unsigned char)c) != 0;
    }
    static int prior(char op) {
        switch (op) {
        case '(': return 0;
        case '+': return 1;
        case '-': return 1;
        case '*': return 2;
        case '/': return 2;
        case '~': return 3; //унарный минус
        }
        return -1;
    }
public:
    TPostfix(string userstring);
    string getinfix() const { return infix; }
    string getpostfix() const { return postfix; }
    void set_variable(char name, double val) { variables[name] = val; }
    const map<char, double>& get_variables() const { return variables; }
    double result();
};

#endif