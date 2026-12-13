// реализация пользовательского приложения

#include "arithmetic.h"
#include <iostream>
#include <string>

int main()
{
	std::string action;

	while (true) {
		std::cout << "enter 0 to exit, 1 to continue\n";
		// читаем всю строку, чтобы в буфере ничего не оставалось
		if (!std::getline(std::cin, action) || action == "0") break;
		if (action != "1") {
			std::cout << "error: enter only 0 or 1\n";
			continue;
		}

		try {
			TPostfix<double> p;
			std::cout << "enter the expression\n";
			std::cin >> p;  // operator>> забирает строку вместе с Enter
			std::cout << p.calculate() << std::endl;
		}
		catch (const std::exception& e) {
			std::cout << "error: " << e.what() << std::endl;
		}
		catch (const char* msg) {   // "Division by zero"
			std::cout << "error: " << msg << std::endl;
		}
	}
}


/*TStack <int> s(10);
	std::cout << "init correct" << std::endl;
	for (int i = 0; i < 10; i++) {
		s.push(i);
		std::cout << i << " have been addded" << std::endl;
	}
	std::cout << "all element have been added" << std::endl;
	std::cout << s.Is_full() << std::endl;
	for (int i = 0; i < 10; i++) {
		std::cout << s.top()<<' '<<s.GetCurr()<<std::endl;
		s.pop();
	}
	std::cout << s.Is_empty();
	return 0;*/

	//TPostfix<double> p;
	//std::cout << "enter the expression\n";
	//std::cin >> p; //ввод человеческой записи
	//double res = p.calculate();