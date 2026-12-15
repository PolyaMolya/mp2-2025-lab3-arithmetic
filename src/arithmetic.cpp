// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"

TPostfix::TPostfix(string userstring) : infix(userstring) {
    check();
    perevod();
}

void TPostfix::check() {
    TStack<int> skobki;
    int state = 0;
    char prev = 0;
    for (int i = 0; i < (int)infix.size(); i++) {
        char c = infix[i];
        if (c == ' ')
            continue;
        if (c == '(') {
            if (state != 0)
                throw invalid_argument("There is no sign before the bracket " + to_string(i + 1));
            skobki.Push(i);
        }
        else if (c == ')') {
            if (state != 1)
                throw invalid_argument("There is no number before the bracket " + to_string(i + 1));
            if (skobki.IsEmpty())
                throw invalid_argument("An extra closing bracket " + to_string(i + 1));
            skobki.Pop();
        }
        else if (c == '-' && state == 0) {
            if (prev != 0 && prev != '(')
                throw invalid_argument("An exyra sign " + to_string(i + 1));
        }
        else if (isoper(c)) {
            if (state != 1)
                throw invalid_argument("There is no number before the sign " + to_string(i + 1));
            state = 0;
        }
        else if (isletter(c)) {
            if (state != 0)
                throw invalid_argument("There is no sign before the varible " + to_string(i + 1));
            variables[c] = 0.0;
            state = 1;
        }
        else if (isnumber(c)) {
            if (state != 0)
                throw invalid_argument("There is no sign before the number " + to_string(i + 1));
            while (i + 1 < (int)infix.size() && isnumber(infix[i + 1]))
                i++;
            if (i + 1 < (int)infix.size() && infix[i + 1] == '.') {
                i++;
                if (i + 1 >= (int)infix.size() || !isnumber(infix[i + 1]))
                    throw invalid_argument("Incorrect number " + to_string(i + 1));
                while (i + 1 < (int)infix.size() && isnumber(infix[i + 1]))
                    i++;
            }
            state = 1;
        }
        else
            throw invalid_argument("Invalid character " + to_string(i + 1));
        prev = c;
    }
    if (state == 0)
        throw invalid_argument("The expression the cut off " + to_string(infix.size()));
    if (!skobki.IsEmpty())
        throw invalid_argument("There is no closing bracket " + to_string(skobki.Top() + 1));
}

void TPostfix::perevod() {
    TStack<char> st;
    bool unar = true;
    for (int i = 0; i < (int)infix.size(); i++) {
        char c = infix[i];
        if (c == ' ')
            continue;
        if (isletter(c)) {
            postfix += c;
            postfix += ' ';
            unar = false;
        }
        else if (isnumber(c)) {
            while (i < (int)infix.size() && (isnumber(infix[i]) || infix[i] == '.'))
                postfix += infix[i++];
            postfix += ' ';
            i--;
            unar = false;
        }
        else if (c == '(') {
            st.Push(c);
            unar = true;
        }
        else if (c == ')') {
            while (st.Top() != '(') {
                postfix += st.Pop();
                postfix += ' ';
            }
            st.Pop();
            unar = false;
        }
        else {
            char op = c;
            if (c == '-' && unar)
                op = '~';
            while (!st.IsEmpty() && prior(st.Top()) >= prior(op)) {
                postfix += st.Pop();
                postfix += ' ';
            }
            st.Push(op);
            unar = true;
        }
    }
    while (!st.IsEmpty()) {
        postfix += st.Pop();
        postfix += ' ';
    }
}

double TPostfix::result() {
    TStack<double> st;
    for (int i = 0; i < (int)postfix.size(); i++) {
        char c = postfix[i];
        if (c == ' ')
            continue;
        if (isletter(c)) {
            st.Push(variables[c]);
        }
        else if (isnumber(c)) {
            string num;
            while (i < (int)postfix.size() && postfix[i] != ' ')
                num += postfix[i++];
            st.Push(stod(num));
        }
        else if (c == '~') {
            st.Push(-st.Pop());
        }
        else {
            double b = st.Pop();
            double a = st.Pop();
            if (c == '+') st.Push(a + b);
            else if (c == '-') st.Push(a - b);
            else if (c == '*') st.Push(a * b);
            else if (c == '/') {
                if (b == 0)
                    throw invalid_argument("delegka na 0");
                st.Push(a / b);
            }
        }
    }
    return st.Pop();
}