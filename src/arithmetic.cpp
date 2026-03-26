#include "arithmetic.h"
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <cmath>

Token::Token() : type(NUMBER), value(""), pos(0) {}

Token::Token(TokenType t, const std::string& v, size_t p)
    : type(t), value(v), pos(p) {}


TPostfix::TPostfix(const std::string& expr) : infix(expr) {}

bool TPostfix::isOperator(char c) const {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int TPostfix::priority(const std::string& op) const {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
    return 0;
}

bool TPostfix::isLeftAssociative(const std::string& op) const {
    return op != "^";
}


void TPostfix::tokenize() {
    tokens.clear();

    for (size_t i = 0; i < infix.size(); i++) {
        char c = infix[i];

        if (isspace(c)) continue;

        if (isdigit(c)) {
            std::string num;
            size_t start = i;

            while (i < infix.size() && (isdigit(infix[i]) || infix[i] == '.')) {
                num += infix[i++];
            }
            i--;

            tokens.emplace_back(NUMBER, num, start);
        }
        else if (isalpha(c)) {
            tokens.emplace_back(VARIABLE, std::string(1, c), i);
        }
        else if (isOperator(c)) {
            tokens.emplace_back(OPERATOR, std::string(1, c), i);
        }
        else if (c == '(' || c == ')') {
            tokens.emplace_back(BRACKET, std::string(1, c), i);
        }
        else {
            throw std::runtime_error("Недопустимый символ на позиции " + std::to_string(i));
        }
    }
}


void TPostfix::validate() {
    if (tokens.empty())
        throw std::runtime_error("Пустое выражение");

    TStack<size_t> st;

    for (size_t i = 0; i < tokens.size(); i++) {
        Token& t = tokens[i];

        if (t.value == "(") {
            st.push(t.pos);
        }
        else if (t.value == ")") {
            if (st.empty())
                throw std::runtime_error("Лишняя ) на позиции " + std::to_string(t.pos));
            st.pop();
        }

        if (i > 0) {
            Token& prev = tokens[i - 1];

            if (prev.type == OPERATOR && t.type == OPERATOR) {
                throw std::runtime_error("Два оператора подряд на позиции " + std::to_string(t.pos));
            }

            if ((prev.type == NUMBER || prev.type == VARIABLE) &&
                (t.type == NUMBER || t.type == VARIABLE)) {
                throw std::runtime_error("Нет оператора между операндами на позиции " + std::to_string(t.pos));
            }
        }
    }

    if (!st.empty())
        throw std::runtime_error("Не закрыта скобка");

    if (tokens.front().type == OPERATOR)
        throw std::runtime_error("Выражение начинается с оператора");

    if (tokens.back().type == OPERATOR)
        throw std::runtime_error("Выражение заканчивается оператором");
}


void TPostfix::toPostfix() {
    postfix.clear();
    TStack<Token> st;

    for (auto& t : tokens) {
        if (t.type == NUMBER || t.type == VARIABLE) {
            postfix.push_back(t);
        }
        else if (t.type == OPERATOR) {
            while (!st.empty() &&
                   st.top().type == OPERATOR &&
                   (
                    (isLeftAssociative(t.value) && priority(t.value) <= priority(st.top().value)) ||
                    (!isLeftAssociative(t.value) && priority(t.value) < priority(st.top().value))
                   )
            ) {
                postfix.push_back(st.top());
                st.pop();
            }
            st.push(t);
        }
        else if (t.value == "(") {
            st.push(t);
        }
        else if (t.value == ")") {
            while (!st.empty() && st.top().value != "(") {
                postfix.push_back(st.top());
                st.pop();
            }
            if (st.empty())
                throw std::runtime_error("Ошибка скобок");
            st.pop();
        }
    }

    while (!st.empty()) {
        if (st.top().value == "(")
            throw std::runtime_error("Ошибка скобок");

        postfix.push_back(st.top());
        st.pop();
    }
}


double TPostfix::calculate() {
    TStack<double> st;

    for (auto& t : postfix) {
        if (t.type == NUMBER) {
            st.push(std::stod(t.value));
        }
        else if (t.type == OPERATOR) {
            if (st.size() < 2)
                throw std::runtime_error("Недостаточно операндов");

            double b = st.top(); st.pop();
            double a = st.top(); st.pop();

            if (t.value == "+") st.push(a + b);
            else if (t.value == "-") st.push(a - b);
            else if (t.value == "*") st.push(a * b);
            else if (t.value == "/") {
                if (b == 0)
                    throw std::runtime_error("Деление на ноль");
                st.push(a / b);
            }
            else if (t.value == "^") {
                st.push(pow(a, b));
            }
        }
        else {
            throw std::runtime_error("Переменные не поддерживаются");
        }
    }

    if (st.size() != 1)
        throw std::runtime_error("Ошибка вычисления");

    return st.top();
}


std::string TPostfix::getPostfixString() const {
    std::ostringstream out;
    for (auto& t : postfix) {
        out << t.value << " ";
    }
    return out.str();
}