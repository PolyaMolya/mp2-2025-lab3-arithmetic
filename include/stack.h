#ifndef __TSTACK_H__
#define __TSTACK_H__

#include <stdexcept>

template <class T>
class TStack {
private:
    T* data;        // массив элементов
    size_t capacity; // текущая вместимость
    size_t topIndex; // индекс вершины (кол-во элементов)

    void resize(size_t newCapacity) {
        T* newData = new T[newCapacity];

        for (size_t i = 0; i < topIndex; i++) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // конструктор
    TStack(size_t initCapacity = 10)
        : capacity(initCapacity), topIndex(0)
    {
        if (capacity == 0)
            capacity = 10;

        data = new T[capacity];
    }

    // деструктор
    ~TStack() {
        delete[] data;
    }

    // конструктор копирования
    TStack(const TStack& other)
        : capacity(other.capacity), topIndex(other.topIndex)
    {
        data = new T[capacity];
        for (size_t i = 0; i < topIndex; i++) {
            data[i] = other.data[i];
        }
    }

    // оператор присваивания
    TStack& operator=(const TStack& other) {
        if (this != &other) {
            delete[] data;

            capacity = other.capacity;
            topIndex = other.topIndex;

            data = new T[capacity];
            for (size_t i = 0; i < topIndex; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // вставка элемента
    void push(const T& value) {
        if (topIndex >= capacity) {
            resize(capacity * 2); 
        }
        data[topIndex++] = value;
    }

    // извлечение элемента
    void pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        --topIndex;
    }

    // просмотр верхнего элемента
    T& top() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data[topIndex - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data[topIndex - 1];
    }

    // проверка на пустоту
    bool empty() const {
        return topIndex == 0;
    }

    // количество элементов
    size_t size() const {
        return topIndex;
    }

    // очистка стека
    void clear() {
        topIndex = 0;
    }
};

#endif // __TSTACK_H__