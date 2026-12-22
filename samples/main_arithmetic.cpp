#include "arithmetic.h"
#include <iostream>

int main() {
    string s;
    cout << "Enter the expression: ";
    getline(cin, s);
    try {
        TPostfix p(s);
        cout << "Postfix: " << p.getpostfix() << endl;
        map<char, double> vars = p.get_variables();
        for (map<char, double>::iterator it = vars.begin(); it != vars.end(); ++it) {
            double x;
            cout << "Enter " << it->first << ": ";
            cin >> x;
            p.set_variable(it->first, x);
        }
        cout << "Result: " << p.result() << endl;
    }
    catch (exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}