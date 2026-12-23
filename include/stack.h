// объявление и реализация шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память

#include <vector>
#include <stdexcept>

template <typename T>
class TStack {
private:
	std::vector<T> data; //container dlya hraneniya elementov steka
	size_t topIndex; //index verhnego elementa steka
public:
	TStack() : topIndex(-1) {}

	size_t size() const { return topIndex + 1; }
	
	bool IsEmpty() const { return topIndex == -1; }

	void Push(const T& value) {
		data.push_back(value);
		topIndex++;
	}

	T Pop() {
		if (IsEmpty())
			throw std::underflow_error("Stack is empty");
		T value = data[topIndex];
		data.pop_back();
		topIndex--;
		return value;
	}

	T Top() const {
		if (IsEmpty())
			throw std::underflow_error("Stack is empty");
		return data[topIndex];
	}

	void Clear() {
		data.clear();
		topIndex = -1;
	}

};