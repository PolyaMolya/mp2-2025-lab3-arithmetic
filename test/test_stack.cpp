#include "stack.h"
#include <gtest.h>
TEST(TstackTest, InitiallyEmpty) {
    Tstack<int> stack;

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.GetSize(), 0);
}

TEST(TstackTest, PushAndPop) {
    Tstack<int> stack;

    stack.Push(10);
    stack.Push(20);

    EXPECT_EQ(stack.GetSize(), 2);
    EXPECT_EQ(stack.Pop(), 20);
    EXPECT_EQ(stack.Pop(), 10);
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TstackTest, TopDoesNotRemoveElement) {
    Tstack<int> stack;

    stack.Push(15);

    EXPECT_EQ(stack.Top(), 15);
    EXPECT_EQ(stack.GetSize(), 1);
}

TEST(TstackTest, ClearStack) {
    Tstack<int> stack;

    stack.Push(10);
    stack.Push(20);
    stack.Clear();

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.GetSize(), 0);
}

TEST(TstackTest, PopFromEmptyStack) {
    Tstack<int> stack;

    EXPECT_THROW(stack.Pop(), std::out_of_range);
}

TEST(TstackTest, TopFromEmptyStack) {
    Tstack<int> stack;

    EXPECT_THROW(stack.Top(), std::out_of_range);
}

TEST(TstackTest, ResizeStack) {
    Tstack<int> stack;

    for (int i = 0; i < 10; i++) {
        stack.Push(i);
    }

    EXPECT_EQ(stack.GetSize(), 10);

    for (int i = 9; i >= 0; i--) {
        EXPECT_EQ(stack.Pop(), i);
    }
}
// создание стека с заданным размером
TEST(TstackTest, CreateWithSize) {
    Tstack<int> stack(5);

    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_EQ(stack.GetSize(), 0);
}

// создание стека с 0 размером
TEST(TstackTest, CreateWithZeroSize) {
    Tstack<int> stack(0);

    EXPECT_TRUE(stack.IsEmpty());
}

// проверка <0 размера
TEST(TstackTest, NegativeSize) {
    EXPECT_THROW(Tstack<int> stack(-1), std::invalid_argument);
}

// копирование стека
TEST(TstackTest, CopyConstructor) {
    Tstack<int> first;

    first.Push(10);
    first.Push(20);
    first.Push(30);

    Tstack<int> second(first);

    EXPECT_EQ(second.GetSize(), 3);
    EXPECT_EQ(second.Pop(), 30);
    EXPECT_EQ(second.Pop(), 20);
    EXPECT_EQ(second.Pop(), 10);
}

// проверка копий
TEST(TstackTest, CopyIndependence) {
    Tstack<int> first;
    first.Push(10);
    first.Push(20);

    Tstack<int> second(first);
    second.Pop();

    EXPECT_EQ(first.GetSize(), 2);
    EXPECT_EQ(second.GetSize(), 1);
}

// оператор присваивания
TEST(TstackTest, AssignmentOperator) {
    Tstack<int> first;
    first.Push(5);
    first.Push(15);

    Tstack<int> second;
    second.Push(100);

    second = first;

    EXPECT_EQ(second.GetSize(), 2);
    EXPECT_EQ(second.Pop(), 15);
    EXPECT_EQ(second.Pop(), 5);
}

// присваивание пустого стека
TEST(TstackTest, AssignmentEmptyStack) {
    Tstack<int> first;
    Tstack<int> second;

    second.Push(10);
    second = first;

    EXPECT_TRUE(second.IsEmpty());
}
// проверка работы с даблами
TEST(TstackTest, DoubleValues) {
    Tstack<double> stack;

    stack.Push(2.5);
    stack.Push(3.7);

    EXPECT_DOUBLE_EQ(stack.Pop(), 3.7);
    EXPECT_DOUBLE_EQ(stack.Pop(), 2.5);
}

// проверка работы со строками
TEST(TstackTest, StringValues) {
    Tstack<std::string> stack;

    stack.Push("hello");
    stack.Push("world");

    EXPECT_EQ(stack.Pop(), "world");
    EXPECT_EQ(stack.Pop(), "hello");
}

// проверка Top после нескольких добавлений
TEST(TstackTest, TopAfterSeveralPushes) {
    Tstack<int> stack;

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);

    EXPECT_EQ(stack.Top(), 3);
    EXPECT_EQ(stack.GetSize(), 3);
}