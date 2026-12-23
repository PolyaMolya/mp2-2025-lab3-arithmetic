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
	bool Misdigit(char c);
	bool Misalpha(char c);
	double VarVal[26];
	bool VarSet[26];
public:
	TPostfix(string expr="");
	string getInfix();
	string getPostfix();
	void setVariable(char name, double value);
	void validate();
	void toPostfix();
	double calculate();

};