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
private:
    T* pMem;
    int top;
    int size;

public:
    TStack() : pMem(nullptr), top(-1), size(0) {}

    TStack(int sz) : top(-1), size(sz) {
        if (sz <= 0)
            throw invalid_argument("size <= 0");
        pMem = new T[sz];
    }

    TStack(const TStack& other) : top(other.top), size(other.size) {
        if (other.pMem == nullptr) {
            pMem = nullptr;
        }
        else {
            pMem = new T[other.size];
            for (int i = 0; i <= top; i++)
                pMem[i] = other.pMem[i];
        }
    }

    ~TStack() {
        delete[] pMem;
    }

    TStack& operator=(const TStack& other) {
        if (this == &other)
            return *this;
        delete[] pMem;
        top = other.top;
        size = other.size;
        if (other.pMem == nullptr) {
            pMem = nullptr;
        }
        else {
            pMem = new T[other.size];
            for (int i = 0; i <= top; i++)
                pMem[i] = other.pMem[i];
        }
        return *this;
    }

    void push(const T& data) {
        if (top == size - 1) {
            int newsize = size * 2;
            if (newsize == 0)
                newsize = 1;
            T* newMem = new T[newsize];
            for (int i = 0; i <= top; i++)
                newMem[i] = pMem[i];
            delete[] pMem;
            pMem = newMem;
            size = newsize;
        }
        pMem[++top] = data;
    }

    T pop() {
        if (top == -1)
            throw out_of_range("pop from empty stack");
        return pMem[top--];
    }

    T Top() const {
        if (top == -1)
            throw out_of_range("top of empty stack");
        return pMem[top];
    }

    bool isempty() const { return top == -1; }
    bool isfull() const { return top == size - 1; }
    int getsize() const { return top + 1; }

    void clear() { top = -1; }
};
