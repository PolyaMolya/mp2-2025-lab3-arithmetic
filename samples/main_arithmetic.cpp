// реализация пользовательского приложения

#include <iostream>
#include <stdio.h>
#include "arithmetic.h"
#include <string>
using namespace std;


int main()
{
	string exp;
    while (exp != "0")
    {
        cout << "Set your expression or Type 0 to end the program. ";
        getline(cin, exp);

        TPostfix vid(exp);
        try
        {
            vid.validate();
            vid.toPostfix();

            cout << "Postfix expression: " << vid.getPostfix() << endl;

            double result = vid.calculate();
            cout << "Result: " << result << endl;
        }
        catch (const runtime_error& er)
        {
            cout << er.what() << endl;
        }
    }
}
