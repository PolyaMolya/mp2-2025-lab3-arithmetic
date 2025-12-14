#include "arithmetic.h"
using namespace std;


int main()
{
	while (true) {
		string input;
		cout << "Enter expression (or 'exit'): ";
		getline(cin, input);
		if (input == "exit") return 0;
		try {
			Postfix p(input);
			cout << "Postfix: " << p.get_postfix() << endl;
			cout << "Result: " << p.calculate() << endl;
		}
		catch (const exception& e) {
			cerr << e.what() << endl;
		}
		system("pause");
		system("cls");
	}
    return 0;
}
