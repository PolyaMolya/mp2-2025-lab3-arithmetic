// реализация пользовательского приложения
#include "arithmetic.h"
#include <iostream>
int main()
{
    std::string insert;
    std::cout << "enter an expression or q to exit" << std::endl;
    while (true) {
        std::cout << "\nexpression: ";
        std::getline(std::cin, insert);
        if (insert == "q") {
            std::cout << "program finished!" << std::endl;
            break;
        }
        try {
            TPostfix expression(insert);
            double result = expression.Calculate();
            std::cout << "result: " << result << std::endl;
        }
        catch (const std::out_of_range&) {
            std::cout << "stack error!" << std::endl;
        }
        catch (const std::invalid_argument&) {
            std::cout << "wrong number!" << std::endl;
        }
        catch (const std::runtime_error& error) {
            std::cout << "expression error: " << error.what() << std::endl;
        }
    }

}

