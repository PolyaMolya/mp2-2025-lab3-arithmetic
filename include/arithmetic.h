#pragma once
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "stack.h"

template <typename T>
class TPostfix
{
private:
    string infix; /*исходное выражение*/
    string postfix; /*результат перевода*/
    string var; /*имена переменных*/
    string* lexems; /*лексемы выражения*/
    int* positions; /*номер первого символа каждой лексемы*/
    string* var_names; /*имена переменных*/
    int size_lexems; /*сколько лексем запонено*/
    int size_var; /*сколько переменных запонено*/

    static bool IsOperator(char x) { return x == '+' || x == '-' || x == '*' || x == '/'; }
    static bool IsDigit(char x) { return (x >= '0' && x <= '9') || x == '.'; }
    static bool IsLetter(char x) { return (x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z') || x == '_'; }

    static int Priority(char x); /*приоритет оператора*/
    void AddError(string& errors, int pos, const string& text); /*собирает сообщения про ошибки*/

    void segment_lexems(string& errors); /*разбиение строки на лексемы*/
    void Errors(string& errors); /*проверка порядка лексем и скобок*/
    void MakePostfix(); /*перевод выражения в постфиксную запись*/
    T calculate_post(const T* values) const; /*вычисление по постфиксной записи*/
public:
    TPostfix(const string& str);
    ~TPostfix();
    TPostfix(const TPostfix& other);
    TPostfix& operator=(const TPostfix& other);

    string GetInf() const { return infix; }
    string GetPost() const { return postfix; }
    string GetOperand() const { return var; }
    int GetVarCount() const { return size_var; }

    T calculate(const T* values) const;
    T calculate() const; /*ввод с клавиатуры*/
};

template <typename T>   /*конструктор*/
TPostfix<T>::TPostfix(const string& str): infix(str), size_lexems(0), size_var(0) 
{
    int max_size = infix.length() + 1;
    lexems = new string[max_size];
    positions = new int[max_size];
    var_names = new string[max_size];

    string errors; /*сообщения об ошибках*/
    segment_lexems(errors);

    if (errors.empty())
        Errors(errors);

    if (!errors.empty())
    {
        delete[] lexems;
        delete[] positions;
        delete[] var_names;
        throw invalid_argument(errors);
    }
    MakePostfix();
}

template <typename T>   /*конструктор копирования*/
TPostfix<T>::TPostfix(const TPostfix& other): infix(other.infix), postfix(other.postfix), var(other.var), size_lexems(other.size_lexems), size_var(other.size_var)
{
    int max_size = infix.length() + 1;
    lexems = new string[max_size];
    positions = new int[max_size];
    var_names = new string[max_size];

    for (int i = 0; i < size_lexems; i++)
    {
        lexems[i] = other.lexems[i];
        positions[i] = other.positions[i];
    }
    for (int i = 0; i < size_var; i++)
        var_names[i] = other.var_names[i];
}

template <typename T>   /*оператор присваивания*/
TPostfix<T>& TPostfix<T>::operator=(const TPostfix& other)
{
    if (this == &other)
        return *this;

    int max_size = other.infix.length() + 1;
    string* new_lexems = new string[max_size];
    int* new_positions = new int[max_size];
    string* new_var_names = new string[max_size];

    for (int i = 0; i < other.size_lexems; i++)
    {
        new_lexems[i] = other.lexems[i];
        new_positions[i] = other.positions[i];
    }
    for (int i = 0; i < other.size_var; i++)
        new_var_names[i] = other.var_names[i];

    delete[] lexems;
    delete[] positions;
    delete[] var_names;
    lexems = new_lexems;
    positions = new_positions;
    var_names = new_var_names;

    infix = other.infix;
    postfix = other.postfix;
    var = other.var;
    size_lexems = other.size_lexems;
    size_var = other.size_var;
    return *this;
}

template <typename T>   /*деструктор*/
TPostfix<T>::~TPostfix()
{
    delete[] lexems;
    delete[] positions;
    delete[] var_names;
}

template <typename T>
int TPostfix<T>::Priority(char x)
{
    if (x == '(') return 0;
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/') return 2;
    if (x == '~') return 3; /*унарный минус*/
    return -1;
}

template <typename T>   /*добавление сообщения об ошибке в конец строки errors*/
void TPostfix<T>::AddError(string& errors, int pos, const string& text)
{
    if (!errors.empty())
        errors += '\n';
    errors += "Error at position " + to_string(pos) + ": " + text; /*to_string превращает число в строку*/
}

template <typename T>   /*разбиение на лексемы*/
void TPostfix<T>::segment_lexems(string& errors)
{
    size_t len = infix.length();
    size_t i = 0;
    int symbol = 1; /*номер текущего символа*/
    bool flag = true; /*может ли сейчас стоять унарный минус*/

    while (i < len)
    {
        char c = infix[i];

        if (c == ' ' || c == '\t' || c == '\r')
        {
            i++;
            symbol++;
        }
        else if (c == '(' || c == ')' || IsOperator(c))
        {
            if (c == '-' && flag)
                lexems[size_lexems] = "~";
            else
                lexems[size_lexems] = string(1, c);
            positions[size_lexems] = symbol;
            size_lexems++;
            flag = (c == '(');
            i++;
            symbol++;
        }
        else if (IsDigit(c))
        {
            string num;
            int dots = 0;
            int err_pos = 0; /*позиция ошибки внутри числа, 0 - ошибки нет*/
            while (i < len && IsDigit(infix[i]))
            {
                if (infix[i] == '.')
                {
                    dots++;
                    if (dots == 2) /*вторая точка в числе - это и есть ошибка*/
                        err_pos = symbol + num.length();
                }
                num += infix[i];
                i++;
            }
            if (err_pos == 0 && num[num.length() - 1] == '.') /*точка в конце: "12." или одна "."*/
                err_pos = symbol + num.length() - 1;
            if (err_pos != 0)
                AddError(errors, err_pos, "invalid number");
            lexems[size_lexems] = num;
            positions[size_lexems] = symbol;
            size_lexems++;
            symbol += num.length();
            flag = false;
        }
        else if (IsLetter(c))
        {
            string name;
            while (i < len && (IsLetter(infix[i]) || (infix[i] >= '0' && infix[i] <= '9')))
            {
                name += infix[i];
                i++;
            }
            lexems[size_lexems] = name;
            positions[size_lexems] = symbol;
            size_lexems++;
            symbol += name.length();
            flag = false;

            bool IsNew = true;
            for (int j = 0; j < size_var; j++)
                if (var_names[j] == name)
                {
                    IsNew = false;
                    break;
                }
            if (IsNew)
            {
                var_names[size_var++] = name;
                if (!var.empty())
                    var += ' ';
                var += name;
            }
        }
        else
        {
            AddError(errors, symbol, "invalid symbol");
            while (i < len && !IsDigit(infix[i]) && !IsLetter(infix[i]) && !IsOperator(infix[i]) && infix[i] != '(' && infix[i] != ')' && infix[i] != ' ')
            {
                i++;
                symbol++;
            }
        }
    }
    if (size_lexems == 0 && errors.empty())
        AddError(errors, 1, "empty expression");
}

template <typename T>    /*проверка порядка лексем и скобок*/
void TPostfix<T>::Errors(string& errors)
{
    TStack<int> brackets; /*позиции открывающих скобок*/
    bool NextOperand = true; /*true, если операнд/(/~, false, если операция*/

    for (int i = 0; i < size_lexems; i++)
    {
        char c = lexems[i][0]; /*нулевой символ лексемы*/
        int p = positions[i]; /*номер символа, с которого эта лексема начинается*/

        if (c == '(')
        {
            if (!NextOperand) /*пример 2(3)*/
                AddError(errors, p, "missing operation sign");
            brackets.push(p);
            NextOperand = true;
        }
        else if (c == ')')
        {
            if (brackets.IsEmpty()) /*нечего закрывать*/
                AddError(errors, p, "extra closing parenthesis");
            else
            {
                brackets.pop();
                if (NextOperand) /*пример () или (a+)*/
                    AddError(errors, p, "missing operand");
                NextOperand = false;
            }
        }
        else if (c == '~')
        {
            NextOperand = true;
        }
        else if (IsOperator(c))
        {
            if (NextOperand) /*пример a+*b или *a */
                AddError(errors, p, "missing operand");
            NextOperand = true;
        }
        else /*число или переменная*/
        {
            if (!NextOperand)
                AddError(errors, p, "missing operation sign");
            NextOperand = false;
        }
    }
    
    if (NextOperand && lexems[size_lexems - 1][0] != ')') /*выражение не должно заканчиваться операцией или "("*/
        AddError(errors, positions[size_lexems - 1], "missing operand after this symbol");
    
    string unclosed;
    while (!brackets.IsEmpty()) /*в стеке остались незакрытые скобки*/
    {
        string tmp;
        AddError(tmp, brackets.pop(), "unclosed opening bracket");
        if (unclosed.empty())
            unclosed = tmp;
        else
            unclosed = tmp + "\n" + unclosed;
    }
    if (!unclosed.empty())
    {
        if (!errors.empty())
            errors += "\n";
        errors += unclosed;
    }
}

template <typename T>   /*перевод в постфиксную запись*/
void TPostfix<T>::MakePostfix()
{
    TStack<string> stack;
    postfix = "";

    for (int i = 0; i < size_lexems; i++)
    {
        const string& symbol = lexems[i];
        char c = symbol[0];

        if (IsDigit(c) || IsLetter(c)) /*операнд сразу в результат*/
            postfix += symbol + " ";
        else if (c == '(' || c == '~') /*( или ~ в стек*/
            stack.push(symbol);
        else if (c == ')')
        {
            while (stack.top() != "(")
                postfix += stack.pop() + " ";
            stack.pop();   // убираем "("
        }
        else   // + - * /
        {
            while (!stack.IsEmpty() && Priority(stack.top()[0]) >= Priority(c))
                postfix += stack.pop() + " ";
            stack.push(symbol);
        }
    }

    while (!stack.IsEmpty())
        postfix += stack.pop() + " ";

    if (!postfix.empty())
        postfix.erase(postfix.length() - 1); /*erase(pos) удаляет всё, начиная с позиции pos и до конца строки*/
}

template <typename T>   /*вычисление по постфиксной записи*/
T TPostfix<T>::calculate_post(const T* values) const
{
    if (size_var > 0 && values == nullptr)
        throw invalid_argument("variable values are not set");

    TStack<T> stack;
    string token;

    for (size_t i = 0; i <= postfix.length(); i++)
    {
        if (i < postfix.length() && postfix[i] != ' ')
        {
            token += postfix[i]; /*лексема ещё читается*/
        }
        else if (!token.empty()) /*дошли до пробела или конца и лексема есть*/
        {
            char c = token[0];
            if (IsDigit(c))
                stack.push(static_cast<T>(stod(token.c_str()))); /*stod превращает строку в число*/
            else if (IsLetter(c))
            {
                int k = 0;
                while (var_names[k] != token)
                    k++;
                stack.push(values[k]);
            }
            else if (c == '~')
                stack.push(-stack.pop());
            else
            {
                T right = stack.pop();
                T left = stack.pop();
                if (c == '+')
                    stack.push(left + right);
                else if (c == '-')
                    stack.push(left - right);
                else if (c == '*')
                    stack.push(left * right);
                else
                {
                    if (right == static_cast<T>(0))
                        throw runtime_error("division by zero");
                    stack.push(left / right);
                }
            }
            token = "";
        }
    }

    T result = stack.pop();
    if (!stack.IsEmpty())
        throw logic_error("extra values left in stack");
    return result;
}

template <typename T>
T TPostfix<T>::calculate(const T* values) const
{
    return calculate_post(values);
}

template <typename T>
T TPostfix<T>::calculate() const
{
    T* values = new T[size_var + 1];
    for (int i = 0; i < size_var; i++)
    {
        while (true)
        {
            string line;
            cout << var_names[i] << " = ";
            if (!getline(cin, line)) /*читает все символы, которые пользователь ввёл с клавиатуры, до нажатия Enter*/
            {
                delete[] values;
                throw runtime_error("input interrupted");
            }
            char* end = nullptr;
            double d = strtod(line.c_str(), &end); /*попытка прочитать число из строки*/
            while (*end == ' ' || *end == '\r')
                end++;
            if (end != line.c_str() && *end == '\0')
            {
                values[i] = static_cast<T>(d);
                break;
            }
            std::cout << "Enter a number\n";
        }
    }

    try
    {
        T result = calculate_post(values);
        delete[] values;
        return result;
    }
    catch (...) /*ловит исключение любого типа*/
    {
        delete[] values;
        throw;
    }
}