// реализаци€ функций и классов дл€ вычислени€ арифметических выражений

#include "arithmetic.h"
#include <cctype>

TPostfix::TPostfix(const string& expr) : infix(expr) {
    priority['('] = 0;
    priority['+'] = 1;
    priority['-'] = 1;
    priority['*'] = 2;
    priority['/'] = 2;
    priority['~'] = 3; // унарный минус

    check();
    convert();
}

void TPostfix::check() {
    TStack<int> brackets;
    int state = 0;   // 0 - ждЄм операнд, 1 - ждЄм операцию
    char prev = 0;   // предыдущий значимый символ

    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];

        if (c == ' ')
            continue;

        if (c == '(') {
            if (state != 0)
                throw invalid_argument("нет знака операции на позиции " + to_string(i + 1));
            brackets.push(i);
        }
        else if (c == ')') {
            if (state != 1)
                throw invalid_argument("нет операнда на позиции " + to_string(i + 1));
            if (brackets.isempty())
                throw invalid_argument("лишн€€ закрывающа€ скобка на позиции " + to_string(i + 1));
            brackets.pop();
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (c == '-' && (prev == 0 || prev == '(')) {
                // унарный минус в начале выражени€ или после скобки
            }
            else {
                if (state != 1)
                    throw invalid_argument("некорректный знак на позиции " + to_string(i + 1));
                state = 0;
            }
        }
        else if (isalpha((unsigned char)c)) {
            if (state != 0)
                throw invalid_argument("нет знака операции на позиции " + to_string(i + 1));
            variables[c] = 0.0;
            state = 1;
        }
        else if (isdigit((unsigned char)c)) {
            if (state != 0)
                throw invalid_argument("нет знака операции на позиции " + to_string(i + 1));
            while (i + 1 < (int)infix.length() && isdigit((unsigned char)infix[i + 1]))
                i++;
            if (i + 1 < (int)infix.length() && infix[i + 1] == '.') {
                i++;
                if (i + 1 >= (int)infix.length() || !isdigit((unsigned char)infix[i + 1]))
                    throw invalid_argument("некорректное число на позиции " + to_string(i + 1));
                while (i + 1 < (int)infix.length() && isdigit((unsigned char)infix[i + 1]))
                    i++;
            }
            state = 1;
        }
        else {
            throw invalid_argument("недопустимый символ на позиции " + to_string(i + 1));
        }

        prev = c;
    }

    if (state == 0)
        throw invalid_argument("незаконченное выражение на позиции " + to_string(infix.length()));
    if (!brackets.isempty())
        throw invalid_argument("не закрыта скобка на позиции " + to_string(brackets.Top() + 1));
}

void TPostfix::convert() {
    TStack<char> st;
    bool unary = true; // признак унарного минуса

    for (int i = 0; i < (int)infix.length(); i++) {
        char c = infix[i];

        if (c == ' ')
            continue;

        if (isalpha((unsigned char)c)) {
            postfix += c;
            postfix += ' ';
            unary = false;
        }
        else if (isdigit((unsigned char)c)) {
            while (i < (int)infix.length() && (isdigit((unsigned char)infix[i]) || infix[i] == '.'))
                postfix += infix[i++];
            postfix += ' ';
            i--;
            unary = false;
        }
        else if (c == '(') {
            st.push(c);
            unary = true;
        }
        else if (c == ')') {
            while (st.Top() != '(') {
                postfix += st.pop();
                postfix += ' ';
            }
            st.pop(); // убираем '('
            unary = false;
        }
        else {
            char op = c;
            if (c == '-' && unary)
                op = '~';
            while (!st.isempty() && priority[st.Top()] >= priority[op]) {
                postfix += st.pop();
                postfix += ' ';
            }
            st.push(op);
            unary = true;
        }
    }

    while (!st.isempty()) {
        postfix += st.pop();
        postfix += ' ';
    }
}

double TPostfix::calculate() {
    TStack<double> st;

    for (int i = 0; i < (int)postfix.length(); i++) {
        char c = postfix[i];

        if (c == ' ')
            continue;

        if (isalpha((unsigned char)c)) {
            st.push(variables[c]);
        }
        else if (isdigit((unsigned char)c)) {
            string num;
            while (i < (int)postfix.length() && postfix[i] != ' ')
                num += postfix[i++];
            st.push(stod(num));
        }
        else if (c == '~') {
            st.push(-st.pop());
        }
        else {
            double b = st.pop();
            double a = st.pop();
            if (c == '+')
                st.push(a + b);
            else if (c == '-')
                st.push(a - b);
            else if (c == '*')
                st.push(a * b);
            else if (c == '/') {
                if (b == 0)
                    throw invalid_argument("деление на ноль");
                st.push(a / b);
            }
        }
    }

    return st.pop();
}
