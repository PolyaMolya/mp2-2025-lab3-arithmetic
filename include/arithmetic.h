// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#include <map>
#include <string>

class TPostfix
{
public:
	TPostfix(const std::string& expression);

	std::string GetInfix() const { return infix; }
	std::string GetPostfix() const { return postfix; }

	void SetVariable(const std::string& name, double value);
	const std::map<std::string, double>& GetVariables() const { return variables; }

	double Calculate() const;

private:
	std::string infix;
	std::string postfix;
	std::map<char, int> priority;
	std::map<std::string, double> variables;

	void Check() const;
	void ToPostfix();
};