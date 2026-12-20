#pragma once
#include <cstddef>
#include <stdexcept>

template<typename T>
class Stack
{
private:
  T* data = nullptr;
  unsigned int size = 0;
  unsigned int capacity = 0;
public:
  Stack(): data(nullptr), size(0), capacity(0) {} 
  Stack(const Stack<T>& s): size(s.size), capacity(s.capacity)
  {
    data = new T[capacity];
    for (unsigned int i = 0; i < size; i++) { data[i] = s.data[i]; } //Копируются именно указатели, а не объекты
  }
  void Push(const T& value)
  {
    if (size == capacity)
    {
      unsigned int new_capacity = capacity ? capacity * 2 : 1;
      T* new_data = new T[new_capacity];
      for (unsigned int i = 0; i < size; i++) { new_data[i] = data[i]; }
      delete[] data;
      data = new_data;
      capacity = new_capacity;
    }
    data[size] = value;
    size++;
  }
  bool IsEmpty() const { return size == 0; }
  T Pop()
  {
    if (IsEmpty()) { throw std::out_of_range("Стек пуст!"); }
    else { return data[--size]; }
  }
  T ShowTop() const
  {
    if (IsEmpty()) { throw std::out_of_range("Стек пуст!"); }
    else { return data[size-1]; }
  }
  unsigned int GetSize() const { return size; }
  void Clean() { size = 0; }
  Stack<T>& operator=(const Stack<T>& st) = delete;
  ~Stack() { delete[] data; }
};
