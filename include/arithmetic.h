// объявление функций и классов для вычисления арифметических выражений
// 
// 
// 

#include "stack.h"
#include <iostream>
#include <vector>
#include <cctype>  //for isdigit, isspace, isalpha, isalnum
#include <string>
#include <stdexcept>  //for runtime error
#include <sstream> // чтение лексем //аналог iostream но для строк



template <typename T>
class TPostfix {
private:
	TStack<T> st;
	std::string postfix;  // строка для хранения постфиксного выражения
	std::string infix;    // строка для хранения инфиксного выражения
	std::string human;    // строка для хранения человеческой записи
	std::vector<int> positions;  // для поиска номера некорректного символа
	std::vector<std::string> var_names;  // имена переменных
	std::vector<T> var_values;           // их значения (под теми же номерами)


	int priority(const std::string& op) {  //мб не понадобится
		if (op == "(") return 0;
		if (op == "+" || op == "-") return 1;
		if (op == "*" || op == "/") return 2;
		if (op == "~") return 3;  // унарный минус
		return -1;
	}

	int find_variable(const std::string& name) {
		for (size_t i = 0; i < var_names.size(); i++)
			if (var_names[i] == name) return static_cast<int>(i);
		return -1;
	}

	// стоит ли в позиции k цифра
	bool is_digit(int k) {
		return k < static_cast<int>(human.length()) && human[k] >= '0' && human[k] <= '9';
	}

	// начинается ли с позиции k число: "5" или ".5" == 0.5
	bool is_number_start(int k) {
		if (is_digit(k)) return true;
		return k < static_cast<int>(human.length()) &&
			(human[k] == '.' || human[k] == ',') && is_digit(k + 1);
	}

	bool is_letter(int k) {
		return k < static_cast<int>(human.length()) &&
			(std::isalpha(static_cast<unsigned char>(human[k])) || human[k] == '_');
	}

	void read_variables(const std::vector<std::string>& s) {
		this->var_names.clear();
		this->var_values.clear();
		for (const std::string& item : s) {
			// пропускаем всё, что не является именем переменной, и уже введённые
			if (!(std::isalpha(static_cast<unsigned char>(item[0])) || item[0] == '_') ||
				this->find_variable(item) != -1) continue;

			std::cout << "enter " << item << " = ";
			std::string line;
			std::getline(std::cin, line);
			for (char& c : line)
				if (c == ',') c = '.';  // как и в выражении, разрешаем запятую

			std::stringstream ss(line);
			double value;
			// должно быть ровно одно число и ничего лишнего
			if (!(ss >> value) || !(ss >> std::ws).eof())
				throw std::runtime_error("invalid value of variable '" + item + "'");
			this->var_names.push_back(item);
			this->var_values.push_back(static_cast<T>(value));
		}
	}


public:
	TPostfix() {}
	T calculate_post();  // вычисление постфиксного выражения   3
	void translate(std::vector<std::string> s); // перевод человеческой записи в постфиксную  2
	std::vector<std::string> divide_lecsems();  // разделение на лексемы  1

	void check_syntax(const std::vector<std::string>& s);
	
	T calculate();  //то, что должно вызываться в main()

	template <typename U>
	friend std::istream& operator >> (std::istream& is, TPostfix<U>& obj);

	template <typename U>
	friend std::ostream& operator << (std::ostream& os, const TPostfix<U>& obj);
};




template <typename U>
std::istream& operator >> (std::istream& is, TPostfix<U>& obj) {
	std::getline(is >> std::ws, obj.human);
	return is;
}

template <typename U>
std::ostream& operator << (std::ostream& os, const TPostfix<U>& obj) {
	os << obj.postfix;
	return os;
}

template <typename T>
std::vector<std::string> TPostfix<T>::divide_lecsems() {
	

	int l = this->human.length();
	std::vector<std::string> res;
	this->positions.clear();


	for (int i = 0; i < l; i++) {
		if (this->human[i] == ' ' || this->human[i] == '\t' ||
			this->human[i] == '\r' || this->human[i] == '\n') continue;

		bool is_unary_minus = (this->human[i] == '-') &&
			(res.empty() || res.back() == "(" || res.back() == "+" ||
				res.back() == "-" || res.back() == "*" || res.back() == "/");

		if (is_number_start(i) || (is_unary_minus && is_number_start(i + 1))) {

			std::string tmp;
			int j = i;
			bool has_dot = false;

			if (this->human[j] == '-') {
				tmp += this->human[j];
				j++;
			}

			while (j < l) {
				int code = static_cast<int>(this->human[j]);
				if (code >= 48 && code <= 57) {
					tmp += this->human[j];
					j++;
				}
				else if ((this->human[j] == '.' || this->human[j] == ',') && !has_dot) {
					has_dot = true;
					tmp += '.';
					j++;
				}
				else {
					break;
				}
			}

			res.push_back(tmp);  
			this->positions.push_back(i + 1);  ////
			i = j - 1;
		}
		else if (is_letter(i)) {  
			int j = i;
			while (is_letter(j) || is_digit(j)) j++;
			res.push_back(this->human.substr(i, j - i));
			this->positions.push_back(i + 1);
			i = j - 1;
		}

		else if (is_unary_minus && i + 1 < l && (this->human[i + 1] == '(' || is_letter(i + 1))) {
			res.push_back("~");
			this->positions.push_back(i + 1);  ////
		}
		else if (this->human[i] == '+' || this->human[i] == '-' || this->human[i] == '*' ||
			this->human[i] == '/' || this->human[i] == '(' || this->human[i] == ')') {
			res.push_back(std::string(1, this->human[i]));
			this->positions.push_back(i + 1);  ////
		}
		else {
			throw std::runtime_error("unknown symbol '" + std::string(1, this->human[i]) +
				"' on position " + std::to_string(i + 1));    
		}
	}

	return res;
}

//вероятнее всего костыль, но хз как по-другому
template <typename T>
void TPostfix<T>::check_syntax(const std::vector<std::string>& s) {  // если этот ужас можно написать проще, то напиши пж как :)
	if (s.empty())
		throw std::runtime_error("empty expression");

	bool expect_operand = true;   // true:ожидается число или '('
	std::vector<int> open;        // позиции незакрытых '('

	for (size_t i = 0; i < s.size(); i++) {
		const std::string& item = s[i];
		int p = this->positions[i];

		if (item == "~") {
			// унарный минус, ожидается операнд
		}
		else if (item == "(") {
			if (!expect_operand)
				throw std::runtime_error("operand before '(' has not been entered on position " + std::to_string(p));
			open.push_back(p);
		}
		else if (item == ")") {
			if (expect_operand)
				throw std::runtime_error("operand before ')' has not been entered on position " + std::to_string(p));
			if (open.empty())
				throw std::runtime_error("extra ')' on position " + std::to_string(p));
			open.pop_back();
			expect_operand = false;
		}
		else if (item == "+" || item == "-" || item == "*" || item == "/") {
			if (expect_operand)
				throw std::runtime_error("operator '" + item + "' without left operand on position " + std::to_string(p));
			expect_operand = true;
		}
		else { // число
			if (!expect_operand)
				throw std::runtime_error("operator before number has not been entered on position " + std::to_string(p));
			expect_operand = false;
		}
	}

	if (expect_operand)
		throw std::runtime_error("expression ends with an operator, operand expected (position " +
			std::to_string(this->human.length()) + ")");
	if (!open.empty())
		throw std::runtime_error("unclosed '(' on position " + std::to_string(open.back()));
}



template <typename T>
void TPostfix<T>::translate(std::vector<std::string> s) {
	TStack<std::string> op_stack;
	this->postfix.clear();  

	for (size_t i = 0; i < s.size(); i++) {
		std::string item = s[i];

		if (item == "(" || item == "~") {
			op_stack.push(item);
		}
		else if (item == ")") {
			while (!op_stack.Is_empty() && op_stack.top() != "(") {
				this->postfix += op_stack.top() + " ";
				op_stack.pop();
			}
			if (!op_stack.Is_empty()) {
				op_stack.pop(); // удаляем '('  
			}
		}
		else if (item == "+" || item == "-" || item == "*" || item == "/") {
			while (!op_stack.Is_empty() && priority(op_stack.top()) >= priority(item)) {
				this->postfix += op_stack.top() + " ";
				op_stack.pop();
			}
			op_stack.push(item);
		}
		else {
			this->postfix += item + " ";
		}
	}

	while (!op_stack.Is_empty()) {
		this->postfix += op_stack.top() + " ";
		op_stack.pop();
	}

	if (!this->postfix.empty() && this->postfix.back() == ' ') {
		this->postfix.pop_back();
	}
}


template <typename T>
T TPostfix<T>::calculate_post() {
	this->st.clear();
	std::stringstream ss(this->postfix);  
	std::string token;

	// Читаем постфиксную строку по лексемам (они разделены пробелами)
	while (ss >> token) {
		if (token == "~") {
			T value = this->st.top();
			this->st.pop();
			this->st.push(-value);
		}
		else if (token == "+" || token == "-" || token == "*" || token == "/") {
			// Извлекаем два верхних операнда (первым извлекается правый!)
			T right = this->st.top();
			this->st.pop();
			T left = this->st.top();
			this->st.pop();

			if (token == "+") this->st.push(left + right);
			else if (token == "-") this->st.push(left - right);
			else if (token == "*") this->st.push(left * right);
			else if (token == "/") {
				if (right == 0) throw "Division by zero";
				this->st.push(left / right);
			}
		}
		else if (std::isalpha(static_cast<unsigned char>(token[0])) || token[0] == '_') {
			this->st.push(this->var_values[this->find_variable(token)]);  // переменная: кладём в стек её значение
		}

		else {
			// Преобразуем строку в число типа T и кладём в стек
			this->st.push(static_cast<T>(std::stod(token)));  //stod - string to double
		}
	}

	return this->st.top();
}



template <typename T>
T TPostfix<T>::calculate() {
	std::vector<std::string> lec = this->divide_lecsems();
	this->check_syntax(lec); //
	this->translate(lec);
	this->read_variables(lec);
	T res = this->calculate_post();
	return res;
}

