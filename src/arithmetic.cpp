// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"

bool Postfix::isoperator(char op) {
    return priority.find(op) != priority.end() && op != '(' && op != ')';
}

bool Postfix::unary_operator(char op) noexcept
{
    return op == '!' || op == '~';
}

std::string Postfix:: erase_spaces(const std::string& str) {
    std::string res = "";
    for (int i = 0; i < str.size();++i) {
        if (!isspace(str[i]))
            res += str[i];
    }
    return res;
}

void Postfix::validate(const std::string& str) {
    if (str.empty()) return;
    if (isoperator(str[0]) && str[0] != '-' ||
        isoperator(str[str.size() - 1]) && str[str.size() - 1] != '!')
        throw std::runtime_error("Syntax error");
    for (int i = 0; i < str.size() - 1; ++i) {
        if (isoperator(str[i]) && isoperator(str[i + 1]))
            throw std::runtime_error("Syntax error");
    }
}

Postfix::Postfix(const std::string& input) : input(erase_spaces(input)) {
    validate(this->input);
    postfix = to_postfix(input);
}

std::string Postfix:: get_postfix() const noexcept {
    std::string visual_postfix = postfix;
        for (char &c : visual_postfix) {
            if (c == '~') c = '-';
        }
        return visual_postfix;
}

std::string Postfix::to_postfix(const std::string& infix) {
    std::string postfix = "";
    Stack<char> ops(infix.size());

    for (int i = 0; i < infix.size(); ++i) {
        const char ch = infix[i];

        if (isspace(ch)) continue;

        if (isdigit(ch) || ch == '.' || isalpha(ch)) {
            while (i < infix.size() && (isdigit(infix[i]) || infix[i] == '.' || isalpha(infix[i]))) {
                postfix += infix[i++];
            }
            postfix += ' ';
            --i;
        }
        else if (ch == '(') {
            ops.push(ch);
        }
        else if (ch == ')') {
            while (!ops.empty() && ops.peek() != '(') {
                postfix += ops.peek();
                postfix += ' ';
                ops.pop();
            }
            if (ops.empty())
                throw std::runtime_error("Mismatched parentheses");
            ops.pop();
        }
        else if (isoperator(ch)) {
            char c = ch;
            if ((c == '-' && (postfix.empty() || i > 0 && (infix[i - 1] == '(' || isoperator(infix[i - 1])))))
                c = '~';
            while (!ops.empty() && priority[ops.peek()] >= priority[c]) {
                postfix += ops.peek();
                postfix += ' ';
                ops.pop();
            }
            ops.push(c);
        }
        else {
            std::string msg = "Invalid character: ";
            msg += ch;
            throw std::runtime_error(msg);
        }
    }

    while (!ops.empty()) {
        if (ops.peek() == '(') {
            throw std::runtime_error("Mismatched parentheses");
        }
        postfix += ops.peek();
        postfix += ' ';
        ops.pop();
    }

    if (!postfix.empty() && postfix.back() == ' ') {
        postfix.pop_back();
    }
    return postfix;
}

double Postfix::calculate() {
    Stack<double> stack(postfix.size());

    for (int i = 0; i < postfix.size(); i++) {
        const char ch = postfix[i];

        if (isspace(ch))
            continue;
        if (isdigit(ch) || ch == '.' || isalpha(ch)) {
            std::string number = "";
            while (i < postfix.size() && (isdigit(postfix[i]) || postfix[i] == '.' || isalpha(postfix[i]))) {
                number += postfix[i];
                i++;
            }
            if(isdigit(number[0]) || number[0] == '.')
                stack.push(stod(number));
            else if (isalpha(number[0])) {
                if (number.length() == 1) { 
                    char var_name = number[0];
                    if (variables.find(var_name) == variables.end()) {
                        throw std::runtime_error("Variable '" + number + "' is not defined");
                    }
                    stack.push(variables[var_name]);
                }
                else {
                    throw std::runtime_error("Only single-letter variables are allowed");
                }
            }
            --i;
        }
        else if (isoperator(ch)) {
            if (!unary_operator(ch)) {
                double a, b;
                b = stack.peek();
                stack.pop();
                a = stack.peek();
                stack.pop();
                if (ch == '+')
                    stack.push(a + b);
                else if (ch == '-')
                    stack.push(a - b);
                else if (ch == '*')
                    stack.push(a * b);
                else if (ch == '/') {
                    if (b == 0)
                        throw std::runtime_error("Division on zero");
                    stack.push(a / b);
                }
                else if (ch == '%') {
                    if (b == 0)
                        throw std::runtime_error("Division on zero");
                    stack.push(fmod(a, b));
                }
                else if (ch == '^')
                    stack.push(pow(a, b));
            }
            else {
                double a;
                a = stack.peek();
                stack.pop();


                if (ch == '!') {
                    if (a - static_cast<int>(a) != 0)
                        throw std::runtime_error("Not an integer");
                    stack.push(factorial(static_cast<int>(a)));
                }
                else if (ch == '~') {
                    stack.push(0 - a);
                }

            }
        }
    }
    if (stack.size() != 1) {
        throw std::runtime_error("Different size");
    }
    return stack.peek();
}

size_t Postfix::factorial(int x) {
    size_t f = 1;

    if (x < 0) {
        throw std::runtime_error("Factorial is not defined for negative numbers.");
    }

    while (x > 0) {
        f = f * x;
        x = x - 1;
    }
    return f;
}

void Postfix::set_variable(char name, double value) {
    variables[name] = value;
}

void Postfix::set_variables(const std::map<char, double>& vars) {
    variables = vars;
}

std::map<char, int> Postfix::priority = {
    {'+', 1}, {'-', 1},
    {'*', 2}, {'/', 2}, {'%', 2},
    {'~', 3},
    {'!', 4}, {'^', 4},
    {'(', 0}
};