// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"
#include "cmath"
int TPostfix::GetPrio(char op)
{
    if (op == '+' || op == '-') 
        return 1;
    if (op == '*' || op == '/') 
        return 2;
    if (op == '~') 
        return 3;
    return 0;
}
bool TPostfix::IsOper(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

bool TPostfix::IsFunction(string s)
{
    return s == "sin" || s == "cos";
}

TPostfix::TPostfix(string expr) {
    infixExp = expr;
    postfixExp = "";
}
string TPostfix::getInfix()
{
    return infixExp;
}
string TPostfix::getPostfix()
{
    return postfixExp;
}

void TPostfix::validate() // Для скобок
{
    if (infixExp.empty())
    {
        throw runtime_error("Error: the expression is empty");
    }


    TStack<int> brackets;
    for (int i = 0; i < infixExp.length(); i++)
    {
        char c = infixExp[i];

        if (c == ' ') 
            continue;
        if (!isalpha(c) && !isdigit(c) && c != '.' && !IsOper(c) && c != '(' && c != ')')
        {
            throw runtime_error("Error in position " + to_string(i) + ": Restricted symbol");
        }

        if (c == '(') 
        {
            brackets.push(i);
        }

        else if (c == ')') 
        {
            if (brackets.IsEmpty()) 
            {
                throw runtime_error("Error in position " + to_string(i) + ": Extra closing bracket");
            }
            brackets.pop();
        }
    }


    if (!brackets.IsEmpty()) 
    {
        int pos = brackets.GetTop();
        throw runtime_error("Error in position " + to_string(pos) + ": Doesn't have a closing bracket");
    }
}
void TPostfix::toPostfix()
{
    validate();

    postfixExp = "";
    TStack<string> operators;
    bool unar = true;
    for (int i = 0; i < infixExp.length(); i++)
    {
        char c = infixExp[i];

        if (c == ' ')
        {
            continue;
        }

        if (isdigit(c) || c == '.')
        {
            string number = "";

            for (int j = i; j < infixExp.length(); j++)
            {
                if (isdigit(infixExp[j]) || infixExp[j] == '.')
                {
                    number += infixExp[j];
                    i = j; 
                }
                else
                {
                    break;
                }
            }
            postfixExp = postfixExp + number + " ";
            unar = false;
        }

        else if (isalpha(c))
        {
            string word = "";
            for (int j = i; j < infixExp.length(); j++)
            {
                if (isalpha(infixExp[j]))
                {
                    word += infixExp[j];
                    i = j;
                }
                else
                {
                    break;
                }
            }
            if (IsFunction(word) == false)
            {
                throw runtime_error("Error: don't know this function " + word);
            }
            operators.push(word);
            unar = false;
        }

        else if (c == '(')
        {
            operators.push("(");
            unar = true;
        }

        else if (c == ')')
        {
            while (operators.IsEmpty() == false && operators.GetTop() != "(")
            {
                postfixExp = postfixExp + operators.GetTop() + " ";
                operators.pop();
            }
            operators.pop();

            if (operators.IsEmpty() == false && IsFunction(operators.GetTop()))
            {
                postfixExp = postfixExp + operators.GetTop() + " ";
                operators.pop();
            }
            unar = false;
        }

        else if (IsOper(c))
        {
            char opChar = c;
            if (c == '-' && unar)
            {
                opChar = '~';
            }
            while (operators.IsEmpty() == false && GetPrio(operators.GetTop()[0]) >= GetPrio(opChar))
            {
                postfixExp = postfixExp + operators.GetTop() + " ";
                operators.pop();
            }
            string op = "";
            op += opChar;
            operators.push(op);
            unar = true;
        }
    }

    while (operators.IsEmpty() == false)
    {
        postfixExp = postfixExp + operators.GetTop() + " ";
        operators.pop();
    }
}

double TPostfix::calculate()
{
    if (postfixExp.empty())
    {
        toPostfix();
    }
    TStack<double> numbers;

    string token = "";

    for (int i = 0; i <= postfixExp.length(); i++)
    {
        if (i == postfixExp.length() || postfixExp[i] == ' ')
        {

            if (token != "")
            {
                if (isdigit(token[0]) || token[0] == '.')
                {
                    try
                    {
                        numbers.push(stod(token));
                    }
                    catch (const exception&)
                    {
                        throw runtime_error("Incorrect number " + token);
                    }
                }

                else if (token.length() == 1 && IsOper(token[0]))
                {
                    if (numbers.size() < 2)
                    {
                        throw runtime_error("Calculation error: not enough operands");
                    }

                    double b = numbers.GetTop();
                    numbers.pop();
                    double a = numbers.GetTop();
                    numbers.pop();

                    double result = 0;
                    if (token[0] == '+')
                    {
                        result = a + b;
                    }
                    if (token[0] == '-')
                    {
                        result = a - b;
                    }
                    if (token[0] == '*')
                    {
                        result = a * b;
                    }
                    if (token[0] == '/')
                    {
                        if (b == 0)
                        {
                            throw runtime_error("Error: Division by zero");
                        }
                        result = a / b;
                    }

                    numbers.push(result);
                }
                else if (token == "~")
                {
                    if (numbers.IsEmpty())
                    {
                        throw runtime_error("Error: not enough operands for unary minus");
                    }
                    double a = numbers.GetTop();
                    numbers.pop();
                    numbers.push(-a);
                }

                else if (IsFunction(token))
                {
                    if (numbers.IsEmpty())
                    {
                        throw runtime_error("Incorrect calculation: Don't have argument for " + token);
                    }

                    double a = numbers.GetTop();
                    numbers.pop();

                    double result = 0;
                    if (token == "sin")
                    {
                        result = sin(a);
                    }
                    if (token == "cos")
                    {
                        result = cos(a);
                    }

                    numbers.push(result);
                }

                token = "";
            }
        }
        else
        {
            token += postfixExp[i];
        }
        
    }
    if (numbers.size() != 1)
    {
        throw runtime_error("Error: incorrect expression");
    }

    return numbers.GetTop();
}
