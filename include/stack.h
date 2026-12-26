#pragma once
#include <cstddef>
#include <stdexcept>

template <typename T>
class stack {
private:
    T* mem;
    size_t top_pointer;   // индекс следующего свободного слота
    size_t capacity;

public:
    stack(size_t size) {
        capacity = (size == 0 ? 1 : size);
        mem = new T[capacity];
        top_pointer = 0;
        if (mem == nullptr) {
            throw std::runtime_error("memory allocation error");
        }
    }

    stack() : stack(1) {}

    stack(const stack&) = delete;
    stack& operator=(const stack&) = delete;

    bool isEmpty() const { return top_pointer == 0; }
    bool isFull()  const { return top_pointer == capacity; }

    void push(const T& elem) {
        if (isFull()) {
            size_t n_capacity = capacity * 2;
            T* n_mem = new T[n_capacity];
            if (n_mem == nullptr) {
                throw std::runtime_error("memory allocation error");
            }
            for (size_t i = 0; i < capacity; ++i)
                n_mem[i] = mem[i];
            delete[] mem;
            mem = n_mem;
            capacity = n_capacity;
        }
        mem[top_pointer++] = elem;
    }

    const T& top() const {
        if (isEmpty())
            throw std::runtime_error("there is no elements");
        return mem[top_pointer - 1];
    }

    T pop() {
        if (isEmpty())
            throw std::runtime_error("there is no elements");
        return mem[--top_pointer];
    }

    size_t count() const { return top_pointer; }

    void clear() { top_pointer = 0; }

    ~stack() { delete[] mem; }
};