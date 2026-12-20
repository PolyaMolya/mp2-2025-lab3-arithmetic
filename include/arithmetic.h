// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#pragma once
#include <iostream>
#include <stdio.h>
#include <stdexcept>
#include "stack.h"
#include <string>
using namespace std;


class TPostfix
{
private:
	string infixExp;
	string postfixExp;
	int GetPrio(char op);
	bool IsOper(char c);
	bool IsFunction(string s);
public:
	TPostfix(string expr="");
	string getInfix();
	string getPostfix();
	void validate();
	void toPostfix();
	double calculate();

};