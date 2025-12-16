#include "arithmetic.h"
#include <iostream>
#include <string>
#include <map>
using namespace std;

void input_variables(map<char, double>& vars, const string& expression) {
    vars.clear();

    for (char ch : expression) {
        if (isalpha(ch)) {
            vars[ch] = 0.0; 
        }
    }

    for (auto& pair : vars) {
        cout << endl << "Enter value for " << pair.first << ": ";
        string value_str;
        getline(cin, value_str);

        try {
            pair.second = stod(value_str);
        }
        catch (const exception& e) {
            cerr << "Invalid number. Setting to 0." << endl;
            pair.second = 0.0;
        }
    }
}

int main() {
    while (true) {
        string input;
        cout << "Enter expression (or 'exit'): ";
        getline(cin, input);

        if (input == "exit") return 0;

        try {
            Postfix p(input);

            bool has_variables = false;
            for (char ch : input) {
                if (isalpha(ch)) {
                    has_variables = true;
                    break;
                }
            }

            if (has_variables) {
                map<char, double> vars;
                input_variables(vars, input);
                p.set_variables(vars);
            }

            cout << endl <<"Postfix: " << p.get_postfix() << endl;
            cout << "Result: " << p.calculate() << endl;
        }
        catch (const exception& e) {
            cerr << "Error: " << e.what() << endl;
        }

        cout << "\nPress Enter to continue...";
        cin.get();
        system("cls");
    }
    return 0;
}
