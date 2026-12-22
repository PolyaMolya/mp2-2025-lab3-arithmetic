// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#pragma once
#include <iostream>
#include "stack.h"
#include <string>
#include <vector>
#include <stdexcept>
class TPostfix {
private:
	std::string insert; //то что ввод€т изначально
	std::vector<std::string> postfix;
	std::vector<std::string> tokens;
    Tstack<double> calculationStack;
public:
	TPostfix(std::string expr) {
		insert = expr;
	}
    TPostfix() {
        insert = "";
    }
    void Split() { //разбивает на токены
        std::string token = "";
        for (int i = 0; i < insert.length(); i++) {
            char c = insert[i];
            if (c == ' ') { //обработка пробелов
                if (token != "") {
                    tokens.push_back(token);
                    token = "";
                }
            }
            else if (c == '-' && IsUnaryMinus(i)) { //првоерка -
                if (token != "") {
                    tokens.push_back(token);
                    token = "";
                }

                tokens.push_back("~"); //унарный минус будет ~
            }
            else if (c == '+' || c == '-' || c == '*' || //обработка операций+скобки
                c == '/' || c == '(' || c == ')') {
                if (token != "") {
                    tokens.push_back(token);
                    token = "";
                }
                tokens.push_back(std::string(1, c));
            }
            else {
                token += c; //остальные символы
            }
        }
        if (token != "") {
            tokens.push_back(token); //сохран€ет последний элемент
        }
    }
    bool IsNumber(std::string token) { //не обрабатывает -
        if (token == "") {
            return false;
        }
        int dots = 0; // счетчики точек и цифр
        int numb = 0;
        for (int i = 0; i < token.length(); i++) {
            if (token[i] >= '0' && token[i] <= '9') {
                numb++;
            }
            else if (token[i] == '.') {
                dots++;
            }
            else {
                return false;
            }
        }

        return numb > 0 && dots <= 1;
    }

bool IsUnaryMinus(int i) {
    if (insert[i] != '-') {
        return false;
    }
    if (i == 0) {
        return true;
    }
    char prev = insert[i - 1]; //провер€ет - на унарность перед скобкой/операцией
    return prev == '(' || prev == '+' || prev == '-' ||
        prev == '*' || prev == '/';
}
void CheckSyntax() { //провер€ет на допустимость элементов
    if (tokens.empty()) {
        throw std::runtime_error("Error");
    }
    bool expectOperand = true; //при true ожидает число/скобку, false-оператор/закр.скобку
    int skobki = 0;
    for (int i = 0; i < tokens.size(); i++) {
        std::string item = tokens[i];
        if (item == "~") {
            if (!expectOperand) {
                throw std::runtime_error("wrong unary minus");
            }
        }
            else if (item == "(") {
                if (!expectOperand) {
                    throw std::runtime_error("miss operator before '('");
                }
                skobki++;
            }
            else if (item == ")") {
                if (expectOperand) {
                    throw std::runtime_error("miss operand before ')'");
                }
                if (skobki == 0) {
                    throw std::runtime_error("Extra ')'");
                }
                skobki--;
                expectOperand = false;
            }
            else if (item == "+" || item == "-" ||
                item == "*" || item == "/") {
                if (expectOperand) {
                    throw std::runtime_error("operator without left operand!");
                }
                expectOperand = true;
            }
            else {
                if (!IsNumber(item)) {
                    throw std::runtime_error("wrong number or token");
                }

                if (!expectOperand) {
                    throw std::runtime_error("miss operator");
                }

                expectOperand = false;
            }
    }
            if (expectOperand) {
                throw std::runtime_error("expression ends with operator");
            }

            if (skobki != 0) {
                throw std::runtime_error("Unclosed '('");
            }
}
 
     int Priority(std::string op) { //приоритет операций
        if (op == "+" || op == "-") return 1;
        if (op == "*" || op == "/") return 2;
        if (op == "~") return 3;

        return 0;
    }
    void Translate() {
        Tstack<std::string> opStack;
        postfix.clear();
        for (int i = 0; i < tokens.size(); i++) {
            std::string item = tokens[i];
            if (IsNumber(item)) {
                postfix.push_back(item);
            }
            else if (item == "(" || item == "~") {
                opStack.Push(item);
            }
            else if (item == ")") {
                while (!opStack.IsEmpty() && opStack.Top() != "(") {
                    postfix.push_back(opStack.Top());
                    opStack.Pop();
                }
                if (!opStack.IsEmpty()) {
                    opStack.Pop();
                }
            }
            else {
                while (!opStack.IsEmpty() &&
                    opStack.Top() != "(" &&
                    Priority(opStack.Top()) >= Priority(item)) {
                    postfix.push_back(opStack.Top());
                    opStack.Pop();
                }
                opStack.Push(item);
            }
        }
        while (!opStack.IsEmpty()) {
            postfix.push_back(opStack.Top());
            opStack.Pop();
        }
    }
    double CalculatePostfix() {
        calculationStack.Clear();
    for (int i = 0; i < postfix.size(); i++) {
        std::string item = postfix[i];
        if (item == "~") {
            double value = calculationStack.Pop();
            calculationStack.Push(-value);
        }
        else if (item == "+" || item == "-" ||
            item == "*" || item == "/") {
            double right = calculationStack.Pop();
            double left = calculationStack.Pop();
            if (item == "+") {
                calculationStack.Push(left + right);
            }
            else if (item == "-") {
                calculationStack.Push(left - right);
            }
            else if (item == "*") {
                calculationStack.Push(left * right);
            }
            else if (item == "/") {
                if (right == 0) {
                    throw std::runtime_error("division by zero!");
                }
                calculationStack.Push(left / right);
            }
        }
        else {
            calculationStack.Push(std::stod(item));
        }
    }
    if (calculationStack.GetSize() != 1) {
        throw std::runtime_error("wrong postfix expression");
    }

    return calculationStack.Pop();
    }
        double Calculate() {
        tokens.clear();
        postfix.clear();
        Split();
        CheckSyntax();
        Translate();
        for (int i = 0; i < postfix.size(); i++) {
            std::cout << postfix[i] << " ";
        }
        std::cout << std::endl;
        return CalculatePostfix();
    }
};                             

