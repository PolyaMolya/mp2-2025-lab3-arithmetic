#include <iostream>
#include <string>
#include "arithmetic.h"
#include <limits>
#include <sstream>

using namespace std;

int extractPosition(const string& error) {
    size_t pos = error.find("position ");
    if (pos != string::npos) {
        pos += 9;
        string numStr = "";
        while (pos < error.length() && isdigit(error[pos])) {
            numStr += error[pos];
            pos++;
        }
        if (!numStr.empty()) {
            return stoi(numStr);
        }
    }
    return -1;
}

void printErrorWithPointer(const string& expression, const string& error) {
    cout << "Error: " << error << endl;
    
    int errorPos = extractPosition(error);
    if (errorPos >= 0) {
        cout << expression << endl;
        for (int i = 0; i < errorPos; i++) {
            cout << " ";
        }
        cout << "^" << endl;
        cout << "Error at position " << errorPos << endl;
    }
}

int main() {
    cout << "Arithmetic Expression Calculator" << endl;
    cout << "Type 'exit' to quit" << endl << endl;
    
    while (true) {
        string input;
        cout << "Enter expression: ";
        getline(cin, input);
        
        if (input == "exit") {
            break;
        }
        
        if (input.empty()) {
            continue;
        }
        
        try {
            TArithmetic calc(input);
            
            string postfixForm = calc.toPostfix();
            
            for (char c : input) {
                if (c >= 'a' && c <= 'z') {
                    double value;
                    string line;
                    while (true) {
                        cout << c << " = ";
                        getline(cin, line);
                    
                        stringstream ss(line);
                        if (ss >> value && ss.eof()) { // checks that there is nothing else in the stream
                            break;
                        }
                    
                        cout << "Please enter a valid number.\n";
                    }
                    calc.setVariable(c, value);
                }
            }

            cout << "Postfix: " << postfixForm << endl;
            cout << "Result: " << calc.calculate() << endl << endl;
            
        } 
        catch (const exception& e) {
            printErrorWithPointer(input, e.what());
            cout << endl;
        }
    }
    
    return 0;
}
