// реализация функций и классов для вычисления арифметических выражений
#include <arithmetic.h>
TPostfix::TPostfix(string userstring) : infix(userstring) {
	priority = { { '(', 0 },{ '+', 1 },{ '-', 1 },{ '*', 2 },{ '/', 2 },{ '~', 3 } };
	check();
	perevod();
}
void TPostfix::check() {
	TStack<int> skobki;
	int state = 0;
	for (int i = 0; i < infix.size(); i++) {
		unsigned char c = infix[i];
		if (c == ' ')
			continue;
		if (c == '(') {
			if (state != 0)
				throw invalid_argument("net znaka na " + to_string(i + 1));
			skobki.push(i);
		}
		else if (c == ')') {
			if (state != 1)
				throw invalid_argument("net chisla na " + to_string(i + 1));
			if (skobki.isempty())
				throw invalid_argument("net skobki na " + to_string(i + 1));
			skobki.pop();
		}
		else if (c == '+' || c == '-' || c == '*' || c == '/') {
			if (c == '-' && state == 0)
				continue;
			if (state != 1)
				throw invalid_argument("incorrect znak na " + to_string(i + 1));
			state = 0;
		}
		else if (isalpha(c)) {
			if (state != 0)
				throw invalid_argument("net znaka na " + to_string(i + 1));
			variables[c] = 0.0;
			state = 1;
		}
		else if (isdigit(c)) {
			if (state != 0)
				throw invalid_argument("net znaka na " + to_string(i + 1));
			while (i + 1 < infix.size() && isdigit((unsigned char)infix[i + 1]))
				i++;
			if (i + 1 < infix.size() && infix[i + 1] == '.') {
				i++;
				if (i + 1 >= infix.size() || !isdigit((unsigned char)infix[i + 1]))
					throw invalid_argument("incorrect chislo na " + to_string(i + 1));
				while (i + 1 < infix.size() && isdigit((unsigned char)infix[i + 1]))
					i++;
			}
			state = 1;
		}
		else
			throw invalid_argument("incorrect simvol na " + to_string(i + 1));
	}
	if (state == 0)
		throw invalid_argument("obrezano virazhenie na " + to_string(infix.size()));
	if (!skobki.isempty())
		throw invalid_argument("nezakr skobka na " + to_string(skobki.TOP() + 1));
}
void TPostfix::perevod() {
	TStack<char> st;
	bool unar = true;
	for (int i = 0; i < infix.size(); i++) {
		unsigned char c = infix[i];
		if (c == ' ')
			continue;
		if (isalpha(c)) {
			postfix += c;
			postfix += ' ';
			unar = false;
		}
		else if (isdigit(c)) {
			while (i < infix.size() && (isdigit((unsigned char)infix[i]) || infix[i] == '.'))
				postfix += infix[i++];
			postfix += ' ';
			i--;
			unar = false;
		}
		else if (c == '(') {
			st.push(c);
			unar = true;
		}
		else if (c == ')') {
			while (st.TOP() != '(') {
				postfix += st.pop();
				postfix += ' ';
			}
			st.pop();
			unar = false;
		}
		else {
			char op = c;
			if (c == '-' && unar)
				op = '~';
			while (!st.isempty() && priority[st.TOP()] >= priority[op]) {
				postfix += st.pop();
				postfix += ' ';
			}
			st.push(op);
			unar = true;
		}
	}
	while (!st.isempty()) {
		postfix += st.pop();
		postfix += ' ';
	}
}
double TPostfix::result() {
	TStack<double> st;
	for (int i = 0; i < postfix.size(); i++) {
		unsigned char c = postfix[i];
		if (c == ' ')
			continue;
		if (isalpha(c)) {
			st.push(variables[c]);
		}
		else if (isdigit(c)) {
			string num;
			while (i < postfix.size() && postfix[i] != ' ')
				num += postfix[i++];
			st.push(stod(num));
		}
		else if (c == '~') {
			st.push(-st.pop());
		}
		else {
			double b = st.pop();
			double a = st.pop();
			if (c == '+') st.push(a + b);
			else if (c == '-') st.push(a - b);
			else if (c == '*') st.push(a * b);
			else if (c == '/') {
				if (b == 0)
					throw invalid_argument("delenie na 0");
				st.push(a / b);
			}
		}
	}
	return st.pop();
}
