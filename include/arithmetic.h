#pragma once
#include "stack.h"
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include <map>
#include <set>

class TPostfix {
private:
    std::string postfix;               // постфиксная запись
    std::string infix;                 // исходная строка от пользователя
    std::vector<int> positions;        // позиция каждой лексемы в infix
    std::map<std::string, double> variables;

    //вспомогательные
    int priority(char t) const {
        if (t == '~') return 3;
        if (t == '*' || t == '/') return 2;
        if (t == '+' || t == '-') return 1;
        if (t == '(') return 0;
        throw std::runtime_error("unknown operator");
    }
    double stringtod(std::string s) {
        double ans = 0;
        double ml = 1;
        double leftp = 0;
        double rightp = 0;
        int i = 0;
        if (s.size() > 1 && s[0] == '-') {
            i++;
            ml = -1.0;
        }
        while (i < s.size() &&s[i] != '.') {
            if (!is_digit(s[i])) {
                throw std::runtime_error("not a number");
            }
            leftp *= 10;
            leftp += s[i] - '0';
            i++;
        }
        i = s.size() - 1;
        while (i >= 0 && s[i] != '.')  {
            rightp += s[i] - '0';
            rightp /= 10;
            i--;
        }
        if (s.find('.') != std::string::npos) {
            ans = leftp + rightp;
        }
        else {
            ans = leftp;
        }
        return ans * ml;

    }
    bool is_digit(char k) const {
        int t = k - '0';
        return (t >= 0 && t <= 9);
    }

    bool is_alpha(char k) const {
        int t = k - 'a';
        int t2 = k - 'A';
        return (t >= 0 && t < 26) || (t2 >= 0 && t2 < 26);
    }

    bool is_ident_start(char k) const { return is_alpha(k); }

    bool is_ident_char(char k) const {
        return is_alpha(k) || k == '_' || is_digit(k);
    }

    bool is_number_start(char k) const {
        return is_digit(k) || k == '.';
    }

    bool is_operand(char c) const {
        return is_number_start(c) || is_ident_start(c);
    }

    std::string read_number(int& i) const {
        std::string ans;
        bool has_dot = false;
        while (is_digit(infix[i]) || infix[i] == '.') {
            if (infix[i] == '.') {
                if (has_dot)
                    throw std::runtime_error("double dot at position " +
                        std::to_string(i + 1));
                if (!is_digit(infix[i + 1]))
                    throw std::runtime_error("no digit after dot at position " +
                        std::to_string(i + 1));
                has_dot = true;
            }
            ans.push_back(infix[i]);
            i++;
        }
        i--;
        return ans;
    }

    std::string read_identifier(int& i) const {
        std::string ans;
        while (is_ident_char(infix[i])) {
            ans.push_back(infix[i]);
            i++;
        }
        i--;
        return ans;
    }

public:
    TPostfix() {}

    std::vector<std::string> divide_lecsems() {
        std::vector<std::string> ans;
        positions.clear();

        int i = 0;
        while (infix[i] != '#') {
            char cur_c = infix[i];

            if (cur_c == ' ' || cur_c == '\t') {
                i++;
                continue;
            }

            if (is_ident_start(cur_c)) {
                positions.push_back(i + 1);
                ans.push_back(read_identifier(i));
            }
            else if (is_number_start(cur_c)) {
                positions.push_back(i + 1);
                ans.push_back(read_number(i));
            }
            else if (cur_c == '-') {
                bool is_unary =
                    ans.empty() ||
                    ans.back() == "(" ||
                    ans.back() == "+" || ans.back() == "-" ||
                    ans.back() == "*" || ans.back() == "/" ||
                    ans.back() == "~";

                positions.push_back(i + 1);
                ans.push_back(is_unary ? "~" : "-");
            }
            else if (std::string("/*+()").find(cur_c) != std::string::npos) {
                positions.push_back(i + 1);
                ans.push_back(std::string(1, cur_c));
            }
            else {
                throw std::runtime_error("invalid symbol '" + std::string(1, cur_c) +
                    "' at position " + std::to_string(i + 1));
            }
            i++;
        }
        return ans;
    }

    void check_syntax(const std::vector<std::string>& s) {
        if (s.empty())
            throw std::runtime_error("empty expression");

        bool exp_operand = true;
        stack<int> t;

        for (size_t i = 0; i < s.size(); i++) {
            int pos = positions[i];

            if (exp_operand) {
                if (s[i] == "~") continue;
                if (s[i] == "(") {
                    t.push(pos);
                    continue;
                }
                if (!is_operand(s[i][0])) {
                    throw std::runtime_error("Expected operand at position " +
                        std::to_string(pos));
                }
                exp_operand = false;
                continue;
            }

            if (s[i] == ")") {
                if (t.isEmpty()) {
                    throw std::runtime_error("Extra ')' at position " +
                        std::to_string(pos));
                }
                t.pop();
                continue;
            }
            if (std::string("/*-+").find(s[i][0]) != std::string::npos) {
                exp_operand = true;
                continue;
            }
            throw std::runtime_error("Expected operation at position " +
                std::to_string(pos));
        }

        if (exp_operand)
            throw std::runtime_error("Expression ends with an operator");
        if (!t.isEmpty())
            throw std::runtime_error("Unclosed '(' at position " +
                std::to_string(t.top()));
    }
    std::string convert_to_postfix(const std::vector<std::string>& tokens) {
        std::string ans;
        stack<char> st;

        for (const auto& tok : tokens) {
            char c = tok[0];

            if (is_operand(c)) {
                ans += tok + " ";
                continue;
            }
            if (c == '(') {
                st.push('(');
                continue;
            }
            if (c == ')') {
                while (!st.isEmpty() && st.top() != '(') {
                    ans += std::string(1, st.pop()) + " ";
                }
                if (!st.isEmpty()) st.pop();
                continue;
            }
            if (c == '~') {
                st.push('~');
                continue;
            }
            while (!st.isEmpty() && st.top() != '(' &&
                priority(st.top()) >= priority(c)) {
                ans += std::string(1, st.pop()) + " ";
            }
            st.push(c);
        }
        while (!st.isEmpty()) {
            ans += std::string(1, st.pop()) + " ";
        }
        if (!ans.empty() && ans.back() == ' ')
            ans.pop_back();
        return ans;
    }
    
    double calculate() {
        stack<double> st;
        std::string c_token;
        for (int i = 0; i <= (int)postfix.size(); i++) {
            char cur = (i < (int)postfix.size()) ? postfix[i] : ' ';
            if (cur != ' ') {
                c_token.push_back(cur);
                continue;
            }
            if (c_token.empty()) {
                continue;
            }
            if (is_number_start(c_token[0])) {
                st.push(stringtod(c_token));
                c_token.clear();
                continue;
            }
            if (is_ident_start(c_token[0])) {
                if (variables.find(c_token) == variables.end()) {
                    throw std::runtime_error("variable '" + c_token + "' has no value");
                }
                st.push(variables[c_token]);
                c_token.clear();
                continue;
            }
            else {
                if (c_token == "~") {
                    double t = st.pop();
                    st.push(-t);
                    c_token.clear();
                    continue;
                }
                double calc = 0;
                double right = st.pop();
                double left = st.pop();
                if (c_token == "+") {
                    calc = left + right;
                }
                else if (c_token == "-") {
                    calc = left - right;
                }
                else if (c_token == "*") {
                    calc = left * right;
                }
                else if (c_token == "/") {
                    if (right == 0) {
                        throw std::runtime_error("division by zero");
                    }
                    calc = left / right;
                }
                st.push(calc);
                c_token.clear();
            }
        }
        return st.pop();
    }
    double evaluate(std::string exp) {
        infix = exp;
        infix += '#';
        prepare();
        return calculate();
    }
    void set_variable(const std::string& name, std::string value) {
        variables[name] = stringtod(value);
    }

    bool has_variable(const std::string& name) const {
        return variables.find(name) != variables.end();
    }

    std::vector<std::string> prepare() {
        auto tokens = divide_lecsems();
        check_syntax(tokens);
        postfix = convert_to_postfix(tokens);
        return tokens;
    }
    std::set<std::string> get_list_of_variables(std::vector<std::string> tokens) {
        std::set<std::string> ans;
        for (auto i : tokens) {
            if (is_alpha(i[0])) {
                ans.insert(i);
            }
        }
        return ans;
    }
    friend std::istream& operator>>(std::istream& is, TPostfix& obj) {
        std::getline(is >> std::ws, obj.infix);
        obj.infix += '#';
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const TPostfix& obj) {
        os << obj.postfix;
        return os;
    }
};