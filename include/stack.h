// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, +
// - извлечение элемента, +
// - просмотр верхнего элемента (без удаления) +
// - проверка на пустоту,  +
// - получение количества элементов в стеке +
// - очистка стека +
// при вставке в полный стек должна перевыделяться память +
#pragma once

template <typename T>
class TStack {
protected:
	T* st;
	int curr;   //number of current element
	int capasity;  //max numbers of elements, (capasity = 100) == 100 elements
public:
	TStack(int _capasity) {
		curr = -1;
		capasity = _capasity;
		st = new T[capasity];
	}
	TStack() {
		curr = -1;
		capasity = 0;
		st = nullptr; //?
	}
	TStack(const TStack& other) {
		curr = other.curr;
		capasity = other.capasity;
		st = new T[capasity];
		for (int i = 0; i <= curr; i++)
			st[i] = other.st[i];
	}
	bool Is_full() {
		return(curr == capasity-1);
	}
	bool Is_empty() {
		return(curr == -1);
	}

	void push(T el) {
		if (this->Is_full()) {
			int new_capasity;
			if (capasity)
				new_capasity = capasity * 2;
			else 
				new_capasity = 1;
			T* tmp = new T[new_capasity];
			for (int i = 0; i <= curr; i++) {
				tmp[i] = st[i];
			}
			delete[] st;
			st = tmp;
			capasity = new_capasity;
		}
		curr++;
		st[curr] = el;
	}
	T& top() {
		if (this->Is_empty())
			throw "stack is empty";
		return st[curr];
	}
	void pop() {
		if (this->Is_empty())
			throw "stack is empty";
		if (curr >= 1)
			curr--;
		else
			curr = -1;
	}
	int GetCurr() {
		return curr;
	}
	void clear() {
		curr = -1;
	 }

	~TStack() {
		delete[] st;
	}

	TStack& operator =(const TStack& other) {
		if (this == &other)
			return *this;
		delete[] st;
		capasity = other.capasity;
		curr = other.curr;
		st = new T[capasity];
		for (int i = 0; i <= curr; i++)
			st[i] = other.st[i];
		return *this;
	}
};