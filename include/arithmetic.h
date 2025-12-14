#pragma once

#include "stack.h"
#include <string>
#include <map>
#include <cctype>
#include <cmath>
#include <stdexcept>

class TArithmetic {
private:
    std::string infix;
    std::string postfix;
    std::map<char, int> priority;
    std::map<char, double> variables;
    
    bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
    }
    
    int getPriority(char c) {
        if (priority.find(c) != priority.end()) {
            return priority[c];
        }
        return 0;
    }
    
    void checkCorrectness() {
        if (infix.empty()) {
            throw std::runtime_error("Error: empty expression");
        }
        
        int brackets = 0;
        bool lastWasOperator = true;
        bool lastWasOpenBracket = false;
        
        for (size_t i = 0; i < infix.length(); i++) {
            char c = infix[i];
            
            if (c == ' ') continue;
            
            if (!isdigit(c) && !(c >= 'a' && c <= 'z') && !isOperator(c) && 
                c != '(' && c != ')' && c != '.') {
                throw std::runtime_error("Error: invalid character '" + 
                    std::string(1, c) + "' at position " + std::to_string(i));
            }
            
            if (c == '.') {
                if (i == 0 || i == infix.length() - 1 || 
                    !isdigit(infix[i-1]) || !isdigit(infix[i+1])) {
                    throw std::runtime_error("Error: invalid decimal point at position " + 
                        std::to_string(i));
                }
            }
            
            if (c == '(') {
                brackets++;
                lastWasOpenBracket = true;
                lastWasOperator = true; // we expect operand after bracket
            }

            else if (c == ')') {
                brackets--;
                if (brackets < 0) {
                    throw std::runtime_error("Error: unmatched closing bracket ')' at position " + 
                        std::to_string(i));
                }
                if (lastWasOperator && !lastWasOpenBracket) {
                    throw std::runtime_error("Error: empty expression inside brackets at position " + 
                        std::to_string(i));
                }
                lastWasOperator = false;
                lastWasOpenBracket = false;
            }

            else if (isOperator(c)) {
                if (c == '-' && (i == 0 || infix[i-1] == '(' || 
                    (i > 0 && infix[i-1] == ' ' && lastWasOpenBracket))) {
                }
                else if (lastWasOperator && !lastWasOpenBracket) {
                    throw std::runtime_error("Error: two operators in a row at position " + 
                        std::to_string(i));
                }
                lastWasOperator = true;
                lastWasOpenBracket = false;
            }

            else if (isdigit(c) || (c >= 'a' && c <= 'z')) {
                lastWasOperator = false;
                lastWasOpenBracket = false;
            }
        }
        
        if (brackets != 0) {
            throw std::runtime_error("Error: unmatched opening bracket '(' - missing " + 
                std::to_string(brackets) + " closing bracket");
        }
        
        if (lastWasOperator && !lastWasOpenBracket) {
            throw std::runtime_error("Error: expression cannot end with an operator");
        }
    }

public:
    TArithmetic(const std::string& expr = "") {
        infix = expr;
        postfix = "";
        
        priority['('] = 1;
        priority[')'] = 1;
        priority['+'] = 2;
        priority['-'] = 2;
        priority['*'] = 3;
        priority['/'] = 3;
        priority['^'] = 4;
    }
    
    void setInfix(const std::string& expr) {
        infix = expr;
        postfix = "";
    }
    
    std::string getInfix() {
        return infix;
    }
    
    std::string getPostfix() {
        return postfix;
    }
    
    std::string toPostfix() {
        checkCorrectness();
        
        TStack<char> stack(100);
        postfix = "";
        bool expectOperand = true;
        
        for (size_t i = 0; i < infix.length(); i++) {
            char c = infix[i];
            
            if (c == ' ') {
                continue;
            }
            
            if (c >= 'a' && c <= 'z') {
                postfix += c;
                postfix += ' ';
                expectOperand = false;
            }

            else if (isdigit(c)) {

                while (i < infix.length() && (isdigit(infix[i]) || infix[i] == '.')) {
                    postfix += infix[i];
                    i++;
                }
                postfix += ' ';
                i--;
                expectOperand = false;
            }

            else if (c == '(') {
                stack.push(c);
                expectOperand = true;
            }

            else if (c == ')') {
                while (!stack.isEmpty() && stack.top() != '(') {
                    postfix += stack.pop();
                    postfix += ' ';
                }
                if (!stack.isEmpty()) {
                    stack.pop();
                }
                expectOperand = false;
            }

            else if (isOperator(c)) {

                if (c == '-' && expectOperand) {
                    postfix += "0 ";
                }
                
                if (c == '^') { // right associative, not left
                    while (!stack.isEmpty() && 
                           stack.top() != '(' && 
                           getPriority(stack.top()) > getPriority(c)) {
                        postfix += stack.pop();
                        postfix += ' ';
                    }
                }

                else {
                    while (!stack.isEmpty() && 
                           stack.top() != '(' && 
                           getPriority(stack.top()) >= getPriority(c)) {
                        postfix += stack.pop();
                        postfix += ' ';
                    }
                }
                stack.push(c);
                expectOperand = true;
            }
        }
        
        while (!stack.isEmpty()) {
            postfix += stack.pop();
            postfix += ' ';
        }
        
        return postfix;
    }
    
    void setVariable(char name, double value) {
        if (name >= 'a' && name <= 'z') {
            variables[name] = value;
        } else {
            throw std::runtime_error("Error: variable name must be a lowercase letter (a-z)");
        }
    }
    
    double calculate() {
        if (postfix.empty()) {
            toPostfix();
        }
        
        TStack<double> stack(100);
        size_t i = 0;
        
        while (i < postfix.length()) {
            char c = postfix[i];
            
            if (c == ' ') {
                i++;
                continue;
            }
            
            if (c >= 'a' && c <= 'z') {
                if (variables.find(c) == variables.end()) {
                    throw std::runtime_error("Error: variable '" + std::string(1, c) + 
                        "' is not defined");
                }
                stack.push(variables[c]);
                i++;
            }

            else if (isdigit(c)) {
                double num = 0;
                bool hasDot = false;
                double fraction = 1.0;
                
                while (i < postfix.length() && (isdigit(postfix[i]) || postfix[i] == '.')) {
                    if (postfix[i] == '.') {
                        hasDot = true;
                        i++;
                        continue;
                    }
                    
                    if (!hasDot) {
                        num = num * 10 + (postfix[i] - '0');
                    } else {
                        fraction *= 0.1;
                        num += (postfix[i] - '0') * fraction;
                    }
                    i++;
                }
                stack.push(num);
            }

            else if (isOperator(c)) {
                if (stack.getsize() < 2) {
                    throw std::runtime_error("Error: invalid expression for calculation");
                }
                
                double b = stack.pop();
                double a = stack.pop();
                
                if (c == '+') {
                    stack.push(a + b);
                }
                else if (c == '-') {
                    stack.push(a - b);
                }
                else if (c == '*') {
                    stack.push(a * b);
                }
                else if (c == '/') {
                    if (fabs(b) < 1e-10) {
                        throw std::runtime_error("Error: division by zero");
                    }
                    stack.push(a / b);
                }
                else if (c == '^') {
                    stack.push(pow(a, b));
                }
                i++;
            }
            else {
                i++;
            }
        }
        
        if (stack.getsize() != 1) {
            throw std::runtime_error("Error: invalid expression - calculation failed");
        }
        
        return stack.pop();
    }
};
