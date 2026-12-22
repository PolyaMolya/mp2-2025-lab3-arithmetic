#include <stdexcept>
template <typename T>
class Tstack {
protected:
	T* arr;
	int Elnumb;
	int capasity;
public:
	Tstack() {
		arr = nullptr;
		Elnumb = 0;
		capasity = 0;
	}
	Tstack(int size) {
		capasity = size;
		Elnumb = 0;
		if (size < 0)
			throw std::invalid_argument("can't be less zero!");
		else if (capasity == 0)
			arr = nullptr;
		else {
			arr = new T[capasity];
		}

	}
	Tstack(const Tstack<T>& other) { //конструктор копирования
		Elnumb = other.Elnumb;
		capasity = other.capasity;
		if (capasity == 0) {
			arr = nullptr;
		}
		else {
			arr = new T[capasity];

			for (int i = 0; i < Elnumb; i++) {
				arr[i] = other.arr[i];
			}
		}
	}
	~Tstack() {
		delete[] arr;
	}
	void Resize() { //увеличение капасити
		int newCapasity = capasity * 2;
		if (newCapasity == 0) {
			newCapasity = 1;
		}
		T* newArr = new T[newCapasity];
		for (int i = 0; i < Elnumb; i++) {
			newArr[i] = arr[i];
		}
		delete[] arr;
		arr = newArr;
		capasity = newCapasity;
	}
	bool IsEmpty() const {
		return Elnumb == 0;
	}
	int GetSize() const {
		return Elnumb;
	}
	void Clear() {
		Elnumb = 0;
	}
	void Push(const T& value) {
		if (Elnumb == capasity)
			Resize();
		arr[Elnumb] = value;
		Elnumb++;
	}
	T Pop() {
		if (IsEmpty()) {
			throw std::out_of_range("stack is empty!");
		}
		Elnumb--;
		return arr[Elnumb];
	}
	T Top() const {
		if (IsEmpty()) {
			throw std::out_of_range("stack is empty!");
		}
		return arr[Elnumb - 1];
	}
	Tstack<T>& operator=(const Tstack<T>& other) {
		if (this == &other) {
			return *this;
		}
		T* newArr = nullptr;
		if (other.capasity > 0) {
			newArr = new T[other.capasity];
			for (int i = 0; i < other.Elnumb; i++) {
				newArr[i] = other.arr[i];
			}
		}
		delete[] arr;
		arr = newArr;
		Elnumb = other.Elnumb;
		capasity = other.capasity;
		return *this;
	}
};