// объявление функций и классов для вычисления арифметических выражений
#pragma once
#include <iostream>
#include "stack.h"
#include <string>
#include <vector>
#include <stdexcept>
class TPostfix {
private:
	std::string insert; //то что вводят изначально
	std::vector<std::string> postfix;
	std::vector<std::string> tokens;
    std::vector<int> tokenPositions;
    Tstack<double> calculationStack;
public:
	TPostfix(std::string expr) {
		insert = expr;
	}
    TPostfix() {
        insert = "";
    }
    void AddToken(std::string value, int position) {
        tokens.push_back(value);
        tokenPositions.push_back(position);
    }
    bool IsUnaryMinus(int i) {
        if (insert[i] != '-') {
            return false;
        }
        if (i == 0) {
            return true;
        }
        char prev = insert[i - 1]; //проверяет - на унарность перед скобкой/операцией
        return prev == '(' || prev == '+' || prev == '-' ||
            prev == '*' || prev == '/';
    }
    void Split() { //разбивает на токены
        tokens.clear();
        tokenPositions.clear();
        int i = 0;
        while (i < insert.length()) {
            char c = insert[i];
            // обработка пробелов
            if (std::isspace((unsigned char)c)) {
                i++;
            }
            // числа и переменные
            else if (std::isalnum((unsigned char)c) ||
                c == '_' || c == '.') {
                int start = i;
                std::string token = "";
                while (i < insert.length() && (std::isalnum((unsigned char)insert[i]) || insert[i] == '_' || insert[i] == '.')) {
                    token += insert[i];
                    i++;
                }
                AddToken(token, start + 1); // унарный минус
            }
            else if (c == '-' && IsUnaryMinus(i)) {
                AddToken("~", i + 1);
                i++;
            }
            // операции и скобки
            else if (c == '+' || c == '-' ||
                c == '*' || c == '/' ||
                c == '(' || c == ')') {
                AddToken(std::string(1, c), i + 1);
                i++;
            }
            // Недопустимый символ
            else {
                AddToken(std::string(1, c), i + 1);
                i++;
            }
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
    bool IsVariable(std::string token) {
        if (token.empty()) {
            return false;
        }
        if (!std::isalpha((unsigned char)token[0]) &&
            token[0] != '_') {
            return false;
        }
        for (int i = 1; i < token.length(); i++) {
            if (!std::isalnum((unsigned char)token[i]) &&
                token[i] != '_') {
                return false;
            }
        }
        return true;
    }
    void CheckSyntax() { //проверяет на допустимость элементов
            if (tokens.empty()) {
                throw std::runtime_error(
                    "empty expression. Position: 1");
            }
            bool expectOperand = true;
            Tstack<int> brackets;

            for (int i = 0; i < tokens.size(); i++) {
                std::string item = tokens[i];
                int position = tokenPositions[i];

                // унарный минус
                if (item == "~") {
                    if (!expectOperand) {
                        throw std::runtime_error(
                            "wrong unary minus. Position: " +
                            std::to_string(position));
                    }
                }
                // открывающая скобка
                else if (item == "(") {
                    if (!expectOperand) {
                        throw std::runtime_error(
                            "missing operator before '('. Position: " +
                            std::to_string(position));
                    }
                    brackets.Push(position);
                }
                // закрывающая скобка
                else if (item == ")") {
                    if (brackets.IsEmpty()) {
                        throw std::runtime_error(
                            "extra ')'. Position: " +
                            std::to_string(position));
                    }
                    if (expectOperand) {
                        throw std::runtime_error(
                            "missing operand before ')'. Position: " +
                            std::to_string(position));
                    }
                    brackets.Pop();
                    expectOperand = false;
                }
                // бинарные операции
                else if (item == "+" || item == "-" ||
                    item == "*" || item == "/") {

                    if (expectOperand) {
                        throw std::runtime_error(
                            "operator without left operand. Position: " +
                            std::to_string(position));
                    }
                    expectOperand = true;
                }
                // число или переменная
                else {
                    if (!IsNumber(item) && !IsVariable(item)) {
                        throw std::runtime_error(
                            "invalid token. Position: " +
                            std::to_string(position));
                    }
                    if (!expectOperand) {
                        throw std::runtime_error(
                            "missing operator. Position: " +
                            std::to_string(position));
                    }
                    expectOperand = false;
                }
            }
            // проверка незакрытых скобок
            if (!brackets.IsEmpty()) {
                throw std::runtime_error(
                    "unclosed '('. Position: " +
                    std::to_string(brackets.Top()));
            }
            // проверка конца выражения
            if (expectOperand) {
                throw std::runtime_error(
                    "missing operand. Position: " +
                    std::to_string(insert.length() + 1));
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
            if ((IsNumber(item)) || IsVariable(item)) {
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
        std::vector<std::string> variableNames;
        std::vector<double> variableValues;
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
        else if (IsNumber(item)) {
            calculationStack.Push(std::stod(item));
        }
        // переменная
        else {
            int index = -1;
            // ищем переменную среди уже введённых
            for (int j = 0; j < variableNames.size(); j++) {
                if (variableNames[j] == item) {
                    index = j;
                    break;
                }
            }
            // если переменная ещё не вводилась
            if (index == -1) {
                double value;
                std::cout << "Enter " << item << ": ";
                if (!(std::cin >> value)) {
                    std::cin.clear();
                    std::cin.ignore(
                        std::numeric_limits<std::streamsize>::max(),'\n');
                    throw std::runtime_error(
                        "incorrect variable value!");
                }
                variableNames.push_back(item);
                variableValues.push_back(value);
                index = variableNames.size() - 1;
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(),'\n');
            }
            calculationStack.Push(variableValues[index]);
        }
    }
    if (calculationStack.GetSize() != 1) {
        throw std::runtime_error(
            "wrong postfix expression!");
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

