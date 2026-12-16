// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, +
// - извлечение элемента, +
// - просмотр верхнего элемента (без удаления) +
// - проверка на пустоту, +
// - получение количества элементов в стеке +
// - очистка стека
// при вставке в полный стек должна перевыделяться память
#define MaxStackSize 256
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <cstring>
template<typename T>
class MyStack {
private:
	T* data;
	int topindex;
	int capacity;
public:
	MyStack(int cp) {
		if (cp < 0 || cp > MaxStackSize) {
			throw std::out_of_range("Stack size is invalid");
		}
		capacity = cp;
		topindex = -1;
		if (capacity > 0) {
			data = (T*)malloc(sizeof(T) * capacity);
			if (data == NULL) {
				throw std::bad_alloc();
			}
		}
		else {
			data = NULL;
		}
	}
	MyStack(const MyStack& other) {
		capacity = other.capacity;
		topindex = other.topindex;
		if (capacity > 0) {
			data = (T*)malloc(sizeof(T) * capacity);
			if (data == NULL) {
				throw std::bad_alloc();
			}
			if (topindex >= 0) {
				memcpy(data, other.data, sizeof(T) * (topindex + 1));
			}
		}
		else {
			data = NULL;
		}
	}
	MyStack& operator=(const MyStack& other) {
		if (this == &other) {
			return *this;
		}
		T* newData = NULL;
		if (other.capacity > 0) {
			newData = (T*)malloc(sizeof(T) * other.capacity);
			if (newData == NULL) {
				throw std::bad_alloc();
			}
			if (other.topindex >= 0) {
				memcpy(newData, other.data, sizeof(T) * (other.topindex + 1));
			}
		}
		free(data);
		data = newData;
		capacity = other.capacity;
		topindex = other.topindex;
		return *this;
	}
	~MyStack() {
		free(data);
		data = NULL;
	}
	bool IsEmpty() {
		if (topindex == -1) {
			return true;
		}
		else {
			return false;
		}
	}
	bool IsFull() const {
		if (topindex + 1 >= capacity) {
			return true;
		}
		else {
			return false;
		}
	}
	void Push(T val) {
		if (IsFull() || capacity == 0) {
			int newCapacity;
			if (capacity == 0) {
				newCapacity = 1;
			}
			else if (capacity == 1) {
				newCapacity = 2;
			}
			else {
				newCapacity = capacity + capacity / 2;
			}
			if (newCapacity > MaxStackSize) {
				throw std::out_of_range("Stack size is invalid");
			}
			T* tempData = (T*)realloc(data, sizeof(T) * newCapacity);
			if (tempData == NULL) {
				throw std::bad_alloc();
			}
			data = tempData;
			capacity = newCapacity;
		}
		topindex++;
		data[topindex] = val;
	}
	T Pop() {
		if (IsEmpty()) {
			throw std::out_of_range("Stack is Emtpy!!!");
		}
		else {
			T tmp = data[topindex];
			topindex--;
			return tmp;
		}
	}
	T TopView() {
		if (IsEmpty()) {
			throw std::out_of_range("Stack is Emtpy!!!");
		}
		return data[topindex];
	}
	int StackSize() const{
		return (topindex+1);
	}
	int StackCapacity() const{
		return capacity;
	}
	void ClearStack() {
		topindex = -1;
	}
};