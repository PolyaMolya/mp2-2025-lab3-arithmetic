#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include <iostream>
#include <algorithm>

template <typename T>
class Stack {
    T* data;
    size_t top;       
    size_t capacity_;  

    void resize() {
        capacity_ *= 2;
        if (capacity_ == 0) capacity_ = 1;
        T* newData = new T[capacity_];
        for (size_t i = 0; i < top; ++i) {
            newData[i] = std::move(data[i]);
        }
        delete[] data;
        data = newData;
    }

public:
    Stack(size_t size = 50) : capacity_(size), top(0) {
        data = new T[capacity_];
    }

    Stack(const Stack& other) : capacity_(other.capacity_), top(other.top) {
        data = new T[capacity_];
        std::copy(other.data, other.data + other.top, data);
    }

    Stack(Stack&& other) noexcept : data(other.data), top(other.top), capacity_(other.capacity_) {
        other.data = nullptr;
        other.top = 0;
        other.capacity_ = 0;
    }

    ~Stack() {
        delete[] data;
        data = nullptr;
    }

    void push(const T& value) {
        if (top >= capacity_) {
            resize(); 
        }
        data[top++] = value;
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        top--;
    }

    T peek() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data[top - 1];
    }

    size_t size() const { return top; }

    size_t capacity() const { return capacity_; }

    bool empty() const { return top == 0; }

    bool full() const { return top == capacity_; }

    Stack& operator=(const Stack& other) {
        if (this != &other) { 
            delete[] data;
            capacity_ = other.capacity_;
            top = other.top;
            data = new T[capacity_];
            std::copy(other.data, other.data + other.top, data);
        }
        return *this;
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            top = other.top;
            capacity_ = other.capacity_;

            other.data = nullptr;
            other.top = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    bool operator==(const Stack& other) const {
        if (top != other.top) return false;
        for (size_t i = 0; i < top; i++) {
            if (data[i] != other.data[i]) return false; 
        }
        return true;
    }

    bool operator!=(const Stack& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Stack& other) {
        os << "[";
        for (size_t i = 0; i < other.top; ++i) {
            os << other.data[i]; 
            if (i != other.top - 1) os << ", ";
        }
        os << "]";
        return os;
    }
};

#endif 