// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память
#pragma once
#include <iostream>
#include <stdio.h>
#include <stdexcept>
using namespace std;
template <typename T>
class TStack
{private:
	T* data;
	int top;
	int capacity;

	void resize()
	{
		capacity *= 2;
		T* newData = new T[capacity];

		for (int i = 0; i <= top; i++) 
		{
			newData[i] = data[i];
		}

		delete[] data;
		data = newData;
	}
public:
	TStack(int startCapacity = 10) 
	{
		capacity = startCapacity;
		data = new T[capacity];
		top = -1;
	}

	~TStack() 
	{
		delete[] data;
		data = nullptr;
	}
	int size()
	{
		return top + 1;
	}

	bool IsEmpty()
	{
		return top == -1;
	}
	bool IsFull()
	{
		return top + 1 >= capacity;
	}

	void push(const T& value) 
	{
		if (IsFull()) 
		{
			resize();
		}
		data[++top] = value;
	}
	void pop() 
	{
		if (IsEmpty()) 
		{
			throw out_of_range("Stack is empty");
		}
		--top;
	}

	T GetTop()
	{
		if (IsEmpty())
		{
			throw out_of_range("Stack is empty");
		}
		return data[top];
	}


	void clear()
	{
		top = -1;
	}
};