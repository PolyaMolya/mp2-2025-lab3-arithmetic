#include <iostream>
#include <string>
#include "arithmetic.h"

int main()
{
    string expression;
    while (true)
    {
        cout << "Enter an expression (empty line to exit): ";
        getline(cin, expression); /*читает все символы, которые пользователь ввёл с клавиатуры, до нажатия Enter*/
        if (expression.empty())
            break;
        try
        {
            TPostfix<double> p(expression);
            cout << "Postfix form: " << p.GetPost() << endl;
            cout << "Result: " << p.calculate() << endl << endl;
        }
        catch (const exception& e)
        {
            cout << e.what() << endl << endl;
        }
    }
    return 0;
}