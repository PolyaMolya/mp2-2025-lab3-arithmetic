// реализация пользовательского приложения

#include <iostream>
#include <stdio.h>
#include "arithmetic.h"
#include <string>
using namespace std;


int main()
{
    while (true)
    {
        string exp;
        cout << "Set your expression or Type 0 to end the program. ";
        getline(cin, exp);
        if (exp == "0")
        {
            cout << "Thank you for using my program";
            break;
        }
        TPostfix vid(exp);
        char answer;
        cout << "Do you have variables? (y/n): ";
        cin >> answer;
        cin.ignore();

        while (answer == 'y')
        {
            char name;
            double value;
            cout << "Enter variable name and value (for example: x 5): ";
            cin >> name >> value;
            cin.ignore();
            vid.setVariable(name, value);

            cout << "Add another variable? (y/n): ";
            cin >> answer;
            cin.ignore();
        }
        try
        {
            vid.validate();
            vid.toPostfix();

            cout << "Postfix expression: " << vid.getPostfix() << endl;

            double result = vid.calculate();
            cout << "Result: " << result << endl<<endl;
        }
        catch (const runtime_error& er)
        {
            cout << er.what() << endl<<endl;
        }
    }
}
