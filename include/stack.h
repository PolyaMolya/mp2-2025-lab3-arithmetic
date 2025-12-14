#include <iostream>

template <typename T>
class TStack {
private:
    T* data;
    int topIndex;
    int size;
public:
    TStack(int size=100){
        if(size <= 0){
            throw std::invalid_argument("Size must be greater than 0");
        }
        this->size = size;
        data = new T[size];
        topIndex = -1;
    } 

    TStack(const TStack& other) {
        size = other.size;
        topIndex = other.topIndex;
        data = new T[size];
        
        for(int i = 0; i <= topIndex; i++) {
            data[i] = other.data[i];
        }
    }

    ~TStack() {
        delete[] data;
        data = nullptr;
    }

    void push(const T& value){
        if(topIndex >= size - 1){
            throw std::overflow_error("Stack overflow");
        }
        data[++topIndex] = value;
    }

    T pop(){
        if(isEmpty()){
            throw std::underflow_error("Stack underflow");
        }
        return data[topIndex--];
    }

    T& top(){
        if(isEmpty()){
            throw std::underflow_error("Stack is empty");
        }
        return data[topIndex];
    }

    void clear() {
        topIndex = -1;
    }

    int getsize() const {
        return topIndex + 1;
    }
    
    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == size - 1;
    }
};   