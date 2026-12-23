// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"
#include "stack.h"
#include <cctype>
#include <stdexcept>


void TArithmetic::Parse() {
    lexems.clear();
    lexemPos.clear();

    for (size_t i = 0; i < infix.size(); ++i) {
        char c = infix[i];
		if (std::isspace(static_cast<unsigned char>(c))) continue;//propuskaem probely

        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' ||
            std::isalpha(static_cast<unsigned char>(c)) ||
            c == '+' || c == '-' || c == '*' || c == '/' ||
            c == '(' || c == ')') {
            lexems.push_back(c);
			lexemPos.push_back(i);//zapisyvaem pozitsiyu lexemy
        }
        else {
            throw std::invalid_argument(
                std::string("Nedopustimyy simvol '") + c +
                "' v pozitsii " + std::to_string(i));
        }
    }
}

void TArithmetic::ToPostfix() {
    postfix.clear();
    TStack<char> stack;

    for (size_t i = 0; i < lexems.size(); ++i) {
        char c = lexems[i];

        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' ||
            std::isalpha(static_cast<unsigned char>(c))) {
			postfix += c; //ecli operand, dobavlyaem na vyhod

            bool curNum = std::isdigit(static_cast<unsigned char>(c)) || c == '.';
            bool nextNum = (i + 1 < lexems.size()) &&
                (std::isdigit(static_cast<unsigned char>(lexems[i + 1])) || lexems[i + 1] == '.');

            if (!(curNum && nextNum))
                postfix += ' ';
        }

        else if (c == '(') {
            stack.Push(c);
        }

        else if (c == ')') {
            while (!stack.IsEmpty() && stack.Top() != '(') {
                postfix += stack.Pop();
                postfix += ' ';
            }
            if (stack.IsEmpty())
                throw std::invalid_argument("Lishnyaya zakryvayushchaya skobka");
            stack.Pop();             
        }
        else if (priority.count(c)) {
            bool isUnary = (c == '-') && (i == 0 || lexems[i - 1] == '(' || priority.count(lexems[i - 1]));
            if (isUnary) {
                stack.Push('~'); 
                continue;
            }
            while (!stack.IsEmpty() && stack.Top() != '(' &&
                priority.count(stack.Top()) &&
                priority[stack.Top()] >= priority[c]) {
                postfix += stack.Pop();
                postfix += ' ';
            }
            stack.Push(c);
        }
    }
    while (!stack.IsEmpty()) {
        if (stack.Top() == '(')
            throw std::invalid_argument("Ne zakryta skobka");
        postfix += stack.Pop();
        postfix += ' ';
    }
}

std::vector<char> TArithmetic::GetOperands() const {
    std::vector<char> res;
    for (char c : lexems) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            bool found = false;
            for (char r : res) if (r == c) { found = true; break; }
            if (!found) res.push_back(c);
        }
    }
    return res;
}

double TArithmetic::Calculate(const std::map<char, double>& values) {
    operands = values;
    TStack<double> stack;

    size_t i = 0;
    while (i < postfix.size()) {
        if (std::isspace(static_cast<unsigned char>(postfix[i]))) { ++i; continue; }

        char c = postfix[i];
        i++;
		//obrabotka operatorov i operandov
        if (std::isalpha(static_cast<unsigned char>(c))) {
            auto it = operands.find(c);
            if (it == operands.end()) {
                size_t pos = 0;
                for (size_t k = 0; k < lexems.size(); ++k)
                    if (lexems[k] == c) { pos = lexemPos[k]; break; }

                throw std::invalid_argument(
                    std::string("Ne zadano znachenie peremennoy '") + c +
                    "' (pozitsiya " + std::to_string(pos) + ")");
            }
            stack.Push(it->second);
        }
        else if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            std::string num(1, c);
            while (i < postfix.size() &&
                (std::isdigit(static_cast<unsigned char>(postfix[i])) || postfix[i] == '.')) {
                num += postfix[i++];
            }
            stack.Push(std::stod(num));
        }
		//obrabotka unarnogo minusa
        else if (c == '~') {
            if (stack.IsEmpty()) throw std::invalid_argument("Net operanda dlya unarnogo minusa");
            stack.Push(-stack.Pop());
        }
		//obrabotka binarnyh operatorov
        else if (priority.count(c)) {
            if (stack.size() < 2)
                throw std::invalid_argument(std::string("Nedostatochno operandov dlya '") + c + "'");
            double b = stack.Pop();
            double a = stack.Pop();
            double r = 0;
            if (c == '+') r = a + b;
            else if (c == '-') r = a - b;
            else if (c == '*') r = a * b;
            else if (c == '/') {
                if (b == 0) throw std::domain_error("Delenie na nol");
                r = a / b;
            }
            stack.Push(r);
        }
        else {
            throw std::invalid_argument(std::string("Nedopustimyy simvol v postfikse: ") + c);
        }
    }
    if (stack.size() != 1)
        throw std::invalid_argument("Nekorrektnoe vyrazhenie");
    return stack.Pop();
}