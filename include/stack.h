// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, +
// - получение количества элементов в стеке +
// - очистка стека +
// при вставке в полный стек должна перевыделяться память
#pragma once
#include <stdexcept>
using namespace std;
template <typename T>
class TStack {
private: 
	T* pMem;
	int top, size;
public:
	TStack():top(-1),size(0),pMem(nullptr){}
	TStack(int sz) :top(-1), size(sz) {
		if (sz <= 0)
			throw invalid_argument("razmer<=0");
		pMem = new T[sz];
	}
	TStack(const TStack& other):top(other.top),size(other.size) {
		if (other.size == 0 || other.pMem == nullptr) {
			pMem = nullptr;
		}
		else {
			pMem = new T[other.size];
			for (int i = 0;i <= top;i++)
				pMem[i] = other.pMem[i];
		}
	}
	~TStack() { delete[] pMem; pMem = nullptr; }
	bool isempty()const { return top == -1; }
	bool isfull()const { return top == size - 1; }
	int getsize() const { return top + 1; }
	void clear() {
		top = -1;
	}
	TStack& operator=(const TStack& other) {
		if (this == &other)
			return *this;
		T* newMem=nullptr;
		if (other.size > 0 && other.pMem != nullptr) {
			newMem = new T[other.size];
			for (int i = 0; i <= other.top; i++)
				newMem[i] = other.pMem[i];
		}
		delete[] pMem;
		pMem = newMem;
		size = other.size;
		top = other.top;
		return *this;
	}
	T TOP() const{
		if (isempty())
			throw out_of_range("stack pust");
		return pMem[top];
	}
	void push(const T& data) {
		if (isfull()) {
			int newsize=size;
			if (newsize != 0)
				newsize = newsize * 2;
			else newsize = 1;
			T* newMem = new T[newsize];
			for (int i = 0;i <= top;i++)
				newMem[i] = pMem[i];
			delete[] pMem;
			pMem = newMem;
			size = newsize;
		}
		pMem[++top] = data;
	}
	T pop() {
		if (isempty())
			throw out_of_range("stack pust");
		return pMem[top--];
	}
};
