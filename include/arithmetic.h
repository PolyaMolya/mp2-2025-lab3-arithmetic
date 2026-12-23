// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#include <string>
#include <vector>
#include <map>

class TArithmetic {
    std::string infix;
    std::string postfix;
    std::vector<char> lexems;
    std::map<char, int> priority;      
    std::vector<size_t> lexemPos;
    std::map<char, double> operands;   
    void Parse();                      
    void ToPostfix();                  
public:
    TArithmetic(std::string infx) : infix(infx) {
        priority = { {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2}, {'~', 3 } };
		Parse();
        ToPostfix();
    }
    std::string GetInfix() const { return infix; }
    std::string GetPostfix() const { return postfix; }
    std::vector<char> GetOperands() const;
    double Calculate(const std::map<char, double>& values);
};