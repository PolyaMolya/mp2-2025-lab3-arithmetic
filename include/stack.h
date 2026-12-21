// объ€вление и реализаци€ шаблонного стека
// стек поддерживает операции: 
// - вставка элемента, 
// - извлечение элемента, 
// - просмотр верхнего элемента (без удалени€)
// - проверка на пустоту, 
// - получение количества элементов в стеке
// - очистка стека
// при вставке в полный стек должна перевыдел€тьс€ пам€ть
#include <stdexcept>

template <typename T>
class TStack
{
public:
    TStack(int size = 16) : count(0), capacity(size)
    {
        if (size <= 0)
            throw std::invalid_argument("размер стека должен быть положительным");
        data = new T[capacity];
    }

    TStack(const TStack& s) : count(s.count), capacity(s.capacity)
    {
        data = new T[capacity];
        for (int i = 0; i < count; i++)
            data[i] = s.data[i];
    }

    TStack& operator=(const TStack& s)
    {
        if (this == &s)
            return *this;
        T* temp = new T[s.capacity];
        for (int i = 0; i < s.count; i++)
            temp[i] = s.data[i];
        delete[] data;
        data = temp;
        count = s.count;
        capacity = s.capacity;
        return *this;
    }

    ~TStack() { delete[] data; }

    bool IsEmpty() const { return count == 0; }
    bool IsFull() const { return count == capacity; }
    int Size() const { return count; }
    void Clear() { count = 0; }

    void Push(const T& value)
    {
        T element = value;
        if (IsFull())
        {
            T* temp = new T[capacity * 2];
            for (int i = 0; i < count; i++)
                temp[i] = data[i];
            delete[] data;
            data = temp;
            capacity *= 2;
        }
        data[count++] = element;
    }

    T Pop()
    {
        if (IsEmpty())
            throw std::out_of_range("стек пуст");
        return data[--count];
    }

    T Top() const
    {
        if (IsEmpty())
            throw std::out_of_range("стек пуст");
        return data[count - 1];
    }

private:
    T* data;
    int count;     // количество элементов
    int capacity;  // размер выделенной пам€ти
};