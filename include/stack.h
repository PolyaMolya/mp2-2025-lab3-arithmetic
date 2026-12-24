// объявление и реализация шаблонного стека
// стек поддерживает операции:
// - вставка элемента,
// - извлечение элемента,
// - просмотр верхнего элемента (без удаления)
// - проверка на пустоту,
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыделяться память

#ifndef __STACK_H__
#define __STACK_H__

#include <cstddef>
#include <stdexcept>

template <class T>
class TStack
{
public:
  explicit TStack(size_t initialCapacity = 16);
  TStack(const TStack& s);
  ~TStack();

  TStack& operator=(const TStack& s);

  void Push(const T& val);
  T Pop();                  // извлекает верхний элемент; для пустого стека - исключение
  T& Top();                 // верхний элемент без удаления; для пустого стека - исключение
  const T& Top() const;

  bool IsEmpty() const { return count == 0; }
  size_t Size() const { return count; }
  void Clear() { count = 0; }

private:
  T* mem;
  size_t capacity;
  size_t count;

  void Reallocate(size_t newCapacity);
};

template <class T>
TStack<T>::TStack(size_t initialCapacity)
  : mem(0), capacity(initialCapacity == 0 ? 1 : initialCapacity), count(0)
{
  mem = new T[capacity];
}

template <class T>
TStack<T>::TStack(const TStack& s)
  : mem(0), capacity(s.capacity), count(s.count)
{
  mem = new T[capacity];
  for (size_t i = 0; i < count; i++)
    mem[i] = s.mem[i];
}

template <class T>
TStack<T>::~TStack()
{
  delete[] mem;
}

template <class T>
TStack<T>& TStack<T>::operator=(const TStack& s)
{
  if (this != &s)
  {
    T* newMem = new T[s.capacity];
    for (size_t i = 0; i < s.count; i++)
      newMem[i] = s.mem[i];
    delete[] mem;
    mem = newMem;
    capacity = s.capacity;
    count = s.count;
  }
  return *this;
}

template <class T>
void TStack<T>::Reallocate(size_t newCapacity)
{
  T* newMem = new T[newCapacity];
  for (size_t i = 0; i < count; i++)
    newMem[i] = mem[i];
  delete[] mem;
  mem = newMem;
  capacity = newCapacity;
}

template <class T>
void TStack<T>::Push(const T& val)
{
  if (count == capacity)
  {
    // val может быть ссылкой на элемент самого стека, поэтому копируем до перевыделения
    T copy = val;
    Reallocate(capacity * 2);
    mem[count++] = copy;
    return;
  }
  mem[count++] = val;
}

template <class T>
T TStack<T>::Pop()
{
  if (count == 0)
    throw std::out_of_range("TStack::Pop: stack is empty");
  return mem[--count];
}

template <class T>
T& TStack<T>::Top()
{
  if (count == 0)
    throw std::out_of_range("TStack::Top: stack is empty");
  return mem[count - 1];
}

template <class T>
const T& TStack<T>::Top() const
{
  if (count == 0)
    throw std::out_of_range("TStack::Top: stack is empty");
  return mem[count - 1];
}

#endif
