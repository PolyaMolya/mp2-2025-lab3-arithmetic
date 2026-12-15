#pragma once
#include <stdexcept>
using namespace std;
template <class T>
class TStack {
    T* pMem;
    int size;
    int top;

    void Resize(int newSize) {
        T* tmp = new T[newSize];
        if (tmp == nullptr) throw bad_alloc();
        for (int i = 0; i <= top; i++) tmp[i] = pMem[i];
        delete[] pMem;
        pMem = tmp;
        size = newSize;
    }
public:
    TStack(int _size = 10) : size(_size), top(-1) {
        if (size <= 0)
            throw invalid_argument("size must be positive");
        pMem = new T[size];
        if (tmp == nullptr) throw bad_alloc();
    }
    TStack(const TStack& other) : size(other.size), top(other.top) {
        pMem = new T[size];
        if (tmp == nullptr) throw bad_alloc();
        for (int i = 0; i <= top; i++) {
            pMem[i] = other.pMem[i];
        }
    }
    TStack(TStack&& other): pMem(other.pMem), size(other.size), top(other.top) {
        other.pMem = nullptr;
        other.size = 0;
        other.top = -1;
    }
    ~TStack() {
        delete[] pMem;
    }

    TStack& operator=(const TStack& other) {
        if (this == &other) return *this;
        T* tmp = new T[other.size];
        if (tmp == nullptr) throw bad_alloc()
        for (int i = 0; i <= other.top; i++) tmp[i] = other.pMem[i];
        delete[] pMem;
        pMem = tmp;
        size = other.size;
        top = other.top;
        return *this;
    }
    TStack& operator=(TStack&& other) {
        if (this == & other) return *this;
        delete[] pMem;
        pMem = other.pMem;
        size = other.size;
        top = other.top;
        other.pMem = nullptr;
        other.size = 0;
        other.top = -1;
        return *this;
    }

    void Push(const T& val) {
        if (top == size - 1) Resize(size * 2);
        pMem[++top] = val;
    }
    T Pop() {
        if (IsEmpty()) throw underflow_error("stack is empty");
        return pMem[top--];
    }
    const T& Top() const {
        if (IsEmpty()) throw underflow_error("stack is empty");
        return pMem[top];
    }
    bool IsEmpty() const {
        return top == -1;
    }
    int Count() const {
        return top + 1;
    }
    void Clear() {
        top = -1;
    }
};