// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"
#include "stack.h"

#include <cctype>
#include <sstream>
#include <stdexcept>

static bool Continues(unsigned char first, unsigned char c)
{
    if (isdigit(first))
        return isdigit(c) || c == '.';
    return isalnum(c) != 0;
}

static std::string Error(size_t i, const std::string& text)
{
    return "символ " + std::to_string(i + 1) + ": " + text + "\n";
}

TPostfix::TPostfix(const std::string& expression) : infix(expression)
{
    priority = { { '(', 0 },{ '+', 1 },{ '-', 1 },{ '*', 2 },{ '/', 2 },{ '~', 3 } };
    Check();
    ToPostfix();
}

void TPostfix::Check() const
{
    if (infix.find_first_not_of(' ') == std::string::npos)
        throw std::invalid_argument("пустое выражение\n");

    TStack<size_t> brackets;
    std::string errors;
    bool needOperand = true;
    char previous = '(';

    for (size_t i = 0; i < infix.size(); i++)
    {
        unsigned char c = infix[i];
        if (c == ' ')
            continue;

        if (isdigit(c) || isalpha(c))
        {
            if (!needOperand)
                errors += Error(i, "пропущен знак операции");

            size_t start = i;
            int dots = 0;
            while (i + 1 < infix.size() && Continues(c, infix[i + 1]))
            {
                i++;
                if (infix[i] == '.')
                    dots++;
            }
            if (dots > 1 || infix[i] == '.')
                errors += Error(start, "неверная запись числа");
            needOperand = false;
        }
        else if (c == '(')
        {
            if (!needOperand)
                errors += Error(i, "пропущен знак операции");
            brackets.Push(i);
            needOperand = true;
        }
        else if (c == ')')
        {
            if (needOperand)
                errors += Error(i, "пропущен операнд");
            if (brackets.IsEmpty())
                errors += Error(i, "нет открывающей скобки");
            else
                brackets.Pop();
            needOperand = false;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (needOperand && !(c == '-' && previous == '('))
                errors += Error(i, "пропущен операнд");
            needOperand = true;
        }
        else
        {
            errors += Error(i, "недопустимый символ");
            needOperand = true;
        }
        previous = c;
    }

    while (!brackets.IsEmpty())
        errors += Error(brackets.Pop(), "нет закрывающей скобки");
    if (needOperand)
        errors += Error(infix.size(), "пропущен операнд");

    if (!errors.empty())
        throw std::invalid_argument(errors);
}

void TPostfix::ToPostfix()
{
    TStack<char> operations;
    char previous = '(';

    for (size_t i = 0; i < infix.size(); i++)
    {
        unsigned char c = infix[i];
        if (c == ' ')
            continue;

        if (isdigit(c) || isalpha(c))
        {
            std::string word(1, c);
            while (i + 1 < infix.size() && Continues(c, infix[i + 1]))
                word += infix[++i];
            if (isalpha(c))
                variables[word] = 0;
            postfix += word + ' ';
        }
        else if (c == '(')
        {
            operations.Push(c);
        }
        else if (c == ')')
        {
            while (operations.Top() != '(')
            {
                postfix += operations.Pop();
                postfix += ' ';
            }
            operations.Pop();
        }
        else
        {
            char operation = c;
            if (c == '-' && previous == '(')
                operation = '~';
            while (!operations.IsEmpty() &&
                priority[operations.Top()] >= priority[operation])
            {
                postfix += operations.Pop();
                postfix += ' ';
            }
            operations.Push(operation);
        }
        previous = c;
    }

    while (!operations.IsEmpty())
    {
        postfix += operations.Pop();
        postfix += ' ';
    }
    postfix.pop_back();
}

void TPostfix::SetVariable(const std::string& name, double value)
{
    if (variables.count(name) == 0)
        throw std::invalid_argument("нет переменной " + name);
    variables[name] = value;
}

double TPostfix::Calculate() const
{
    TStack<double> operands;
    std::istringstream words(postfix);
    std::string word;

    while (words >> word)
    {
        if (isdigit((unsigned char)word[0]))
        {
            operands.Push(std::stod(word));
        }
        else if (isalpha((unsigned char)word[0]))
        {
            operands.Push(variables.find(word)->second);
        }
        else if (word == "~")
        {
            operands.Push(-operands.Pop());
        }
        else
        {
            double right = operands.Pop();
            double left = operands.Pop();
            if (word == "+")
                operands.Push(left + right);
            else if (word == "-")
                operands.Push(left - right);
            else if (word == "*")
                operands.Push(left * right);
            else
            {
                if (right == 0)
                    throw std::invalid_argument("деление на ноль\n");
                operands.Push(left / right);
            }
        }
    }
    return operands.Pop();
}