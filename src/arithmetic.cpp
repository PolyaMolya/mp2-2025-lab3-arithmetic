// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"
#include "stack.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <set>
#include <sstream>
#include <stdexcept>

namespace
{
    bool IsFunctionName(const std::string& s)
    {
        return s == "sin" || s == "cos" || s == "tan" || s == "ln" ||
            s == "exp" || s == "sqrt" || s == "abs";
    }

    bool ErrorLess(const TError& a, const TError& b)
    {
        return a.pos < b.pos;
    }

    std::string Quote(const std::string& s)
    {
        return "'" + s + "'";
    }
}

TPostfix::TPostfix(const std::string& s) : infix(s)
{
    Tokenize();
    Check();
    if (errors.empty())
        ToPostfix();
}

// Разбиение строки на лексемы; недопустимые символы и некорректные числа
// попадают в список ошибок.
void TPostfix::Tokenize()
{
    size_t n = infix.size();
    size_t i = 0;

    while (i < n)
    {
        unsigned char c = static_cast<unsigned char>(infix[i]);

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n')
        {
            i++;
        }
        else if (std::isdigit(c) || c == '.')
        {
            size_t start = i;
            int dots = 0, digits = 0;
            while (i < n && (std::isdigit(static_cast<unsigned char>(infix[i])) || infix[i] == '.'))
            {
                if (infix[i] == '.') dots++; else digits++;
                i++;
            }
            std::string text = infix.substr(start, i - start);
            if (dots > 1 || digits == 0)
                errors.push_back(TError(start, "invalid number " + Quote(text)));
            // токен добавляем в любом случае, чтобы не плодить лишних ошибок
            tokens.push_back(TToken(NUMBER, text, std::strtod(text.c_str(), 0), start));
        }
        else if (std::isalpha(c) || c == '_')
        {
            size_t start = i;
            while (i < n && (std::isalnum(static_cast<unsigned char>(infix[i])) || infix[i] == '_'))
                i++;
            std::string name = infix.substr(start, i - start);

            size_t j = i;
            while (j < n && (infix[j] == ' ' || infix[j] == '\t'))
                j++;
            bool followedByParen = (j < n && infix[j] == '(');

            if (IsFunctionName(name))
                tokens.push_back(TToken(FUNCTION, name, 0, start));
            else if (followedByParen)
                errors.push_back(TError(start, "unknown function " + Quote(name)));
            else
                tokens.push_back(TToken(VARIABLE, name, 0, start));
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            tokens.push_back(TToken(OPERATOR, std::string(1, static_cast<char>(c)), 0, i));
            i++;
        }
        else if (c == '(')
        {
            tokens.push_back(TToken(LPAREN, "(", 0, i));
            i++;
        }
        else if (c == ')')
        {
            tokens.push_back(TToken(RPAREN, ")", 0, i));
            i++;
        }
        else
        {
            if (c >= 32 && c < 127)
                errors.push_back(TError(i, "invalid character " + Quote(std::string(1, static_cast<char>(c)))));
            else
            {
                std::ostringstream os;
                os << "invalid character (code " << static_cast<int>(c) << ")";
                errors.push_back(TError(i, os.str()));
            }
            i++;
        }
    }
}

// Проверка корректности: баланс скобок (позиции скобок хранятся в стеке),
// пропущенные операнды и операции. Унарный минус допускается в начале
// выражения и после '('; такие операции помечаются типом UNARY_MINUS.
void TPostfix::Check()
{
    TStack<size_t> brackets;
    bool expectOperand = true;
    bool hasPrev = false;
    TTokenType prev = NUMBER;

    for (size_t i = 0; i < tokens.size(); i++)
    {
        TToken& t = tokens[i];

        switch (t.type)
        {
        case NUMBER:
        case VARIABLE:
            if (!expectOperand)
                errors.push_back(TError(t.pos, "missing operator before " + Quote(t.text)));
            expectOperand = false;
            break;

        case FUNCTION:
            if (!expectOperand)
                errors.push_back(TError(t.pos, "missing operator before function " + Quote(t.text)));
            if (i + 1 < tokens.size() && tokens[i + 1].type == LPAREN)
                expectOperand = true;
            else
            {
                errors.push_back(TError(t.pos, "'(' expected after function " + Quote(t.text)));
                expectOperand = false;
            }
            break;

        case LPAREN:
            if (!expectOperand)
                errors.push_back(TError(t.pos, "missing operator before '('"));
            brackets.Push(t.pos);
            expectOperand = true;
            break;

        case RPAREN:
            if (brackets.IsEmpty())
                errors.push_back(TError(t.pos, "unmatched ')'"));
            else
            {
                brackets.Pop();
                if (expectOperand)
                    errors.push_back(TError(t.pos, "operand expected before ')'"));
            }
            expectOperand = false;
            break;

        default: // OPERATOR
            if (expectOperand)
            {
                if (t.text == "-" && (!hasPrev || prev == LPAREN))
                    t.type = UNARY_MINUS;
                else
                    errors.push_back(TError(t.pos, "operand expected before " + Quote(t.text) +
                        " (unary minus is allowed only at the start or after '(')"));
            }
            else
                expectOperand = true;
            break;
        }

        prev = t.type;
        hasPrev = true;
    }

    if (tokens.empty() && errors.empty())
        errors.push_back(TError(0, "expression is empty"));
    else if (!tokens.empty() && expectOperand)
        errors.push_back(TError(infix.size(), "operand expected at the end of expression"));

    while (!brackets.IsEmpty())
        errors.push_back(TError(brackets.Pop(), "unclosed '('"));

    std::stable_sort(errors.begin(), errors.end(), ErrorLess);
}

int TPostfix::Priority(const TToken& t)
{
    switch (t.type)
    {
    case OPERATOR:
        return (t.text == "+" || t.text == "-") ? 1 : 2;
    case UNARY_MINUS:
        return 3;
    case FUNCTION:
        return 4;
    default:
        return 0; // скобки
    }
}

// Алгоритм сортировочной станции (Дейкстра)
void TPostfix::ToPostfix()
{
    TStack<TToken> st;

    for (size_t i = 0; i < tokens.size(); i++)
    {
        const TToken& t = tokens[i];

        switch (t.type)
        {
        case NUMBER:
        case VARIABLE:
            postfix.push_back(t);
            break;

        case FUNCTION:
        case LPAREN:
        case UNARY_MINUS: // префиксная операция: слева от нее выталкивать нечего
            st.Push(t);
            break;

        case RPAREN:
            while (st.Top().type != LPAREN)
                postfix.push_back(st.Pop());
            st.Pop(); // '('
            if (!st.IsEmpty() && st.Top().type == FUNCTION)
                postfix.push_back(st.Pop());
            break;

        default: // бинарная операция, левоассоциативная
            while (!st.IsEmpty() && st.Top().type != LPAREN && Priority(st.Top()) >= Priority(t))
                postfix.push_back(st.Pop());
            st.Push(t);
            break;
        }
    }

    while (!st.IsEmpty())
        postfix.push_back(st.Pop());
}

std::string TPostfix::GetPostfix() const
{
    if (!IsCorrect())
        throw std::logic_error("TPostfix::GetPostfix: expression is incorrect");

    std::string res;
    for (size_t i = 0; i < postfix.size(); i++)
    {
        if (i > 0)
            res += ' ';
        res += (postfix[i].type == UNARY_MINUS) ? "~" : postfix[i].text;
    }
    return res;
}

std::vector<std::string> TPostfix::GetVariables() const
{
    std::vector<std::string> res;
    std::set<std::string> seen;

    for (size_t i = 0; i < tokens.size(); i++)
        if (tokens[i].type == VARIABLE && seen.insert(tokens[i].text).second)
            res.push_back(tokens[i].text);
    return res;
}

double TPostfix::Calculate(const TVariables& vars) const
{
    if (!IsCorrect())
        throw std::logic_error("TPostfix::Calculate: expression is incorrect");

    TStack<double> st;

    for (size_t i = 0; i < postfix.size(); i++)
    {
        const TToken& t = postfix[i];

        switch (t.type)
        {
        case NUMBER:
            st.Push(t.value);
            break;

        case VARIABLE:
        {
            TVariables::const_iterator it = vars.find(t.text);
            if (it == vars.end())
                throw std::runtime_error("value of variable " + Quote(t.text) + " is not set");
            st.Push(it->second);
            break;
        }

        case UNARY_MINUS:
            st.Push(-st.Pop());
            break;

        case FUNCTION:
        {
            double a = st.Pop();
            if (t.text == "sin")       st.Push(std::sin(a));
            else if (t.text == "cos")  st.Push(std::cos(a));
            else if (t.text == "tan")  st.Push(std::tan(a));
            else if (t.text == "exp")  st.Push(std::exp(a));
            else if (t.text == "abs")  st.Push(std::fabs(a));
            else if (t.text == "ln")
            {
                if (a <= 0)
                    throw std::domain_error("ln: argument must be positive");
                st.Push(std::log(a));
            }
            else // sqrt
            {
                if (a < 0)
                    throw std::domain_error("sqrt: argument must be non-negative");
                st.Push(std::sqrt(a));
            }
            break;
        }

        default: // бинарная операция
        {
            double b = st.Pop();
            double a = st.Pop();
            if (t.text == "+")       st.Push(a + b);
            else if (t.text == "-")  st.Push(a - b);
            else if (t.text == "*")  st.Push(a * b);
            else
            {
                if (b == 0)
                    throw std::domain_error("division by zero");
                st.Push(a / b);
            }
            break;
        }
        }
    }

    return st.Pop();
}
