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
#include <stdexcept>
using namespace std;

template <typename T>
class TStack {
protected:
	int current;   /*номер текущего элемента*/
	int size;  /*максимальное количество элементов*/
	T* data;
public:
	TStack() : current(-1), size(0), data(nullptr) {}

	TStack(int sz) {
		current= -1;
		size=sz;
		if (size <=0)
			throw invalid_argument("Size must be positive");
		data = new T[size];
	}

	TStack(const TStack& s) {
		current = s.current;
		size = s.size;
		if (s.size == 0 || s.data == nullptr) {
			data = nullptr;
		}
		else {
			data = new T[s.size];
			for (int i = 0; i <= current; i++)
				data[i] = s.data[i];
		}
	}

	bool IsEmpty() const { /*true, если стек пуст*/
		return(current == -1);
	}

	bool IsFull() const { /*true, если стек полон*/
		return(current == size - 1);
	}

	int Getsize() const { /*кол-во элементов*/
		return current+1;
	}
	
	void clear() {
		current = -1;
	}

	void push(const T& element) {
		if (IsFull()) {
			int new_size;
			if (size != 0)
				new_size = size * 2;
			else
				new_size = 1;
			T* tmp = new T[new_size];
			for (int i = 0; i <= current; i++) {
				tmp[i] = data[i];
			}
			delete[] data;
			data = tmp;
			size = new_size;
		}
		current++;
		data[current] = element;
	}

	T top() const { /*возвращает верхний элемент*/
		if (IsEmpty())
			throw out_of_range("stack is empty");
		return data[current];
	}

	T pop() { /*возвращает и удаляет верхний элемент*/
		if (IsEmpty())
			throw out_of_range("stack is empty");
		return data[current--];
	}
	
	~TStack() {
		delete[] data;
		data = nullptr;
	}

	TStack& operator =(const TStack& s) {
		if (this == &s)
			return *this;
		if (s.size <= 0 || s.data == nullptr) {
			delete[] data;
			data = nullptr;
			size = 0;
			current = -1;
			return *this;
		}
		T* tmp = new T[s.size];
		for (int i = 0; i <= s.current; i++)
			tmp[i] = s.data[i];
		delete[] data;
		data = tmp;
		size = s.size;
		current = s.current;
		return *this;
	}
};