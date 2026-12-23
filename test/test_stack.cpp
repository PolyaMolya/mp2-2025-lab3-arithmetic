// тесты для стека

#include "stack.h"
#include <gtest.h>

#include <stdexcept>

TEST(TStackTest, EmptyByDefault) {
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(TStackTest, PushTopPop) {
    TStack<int> s;
    s.Push(10);
    s.Push(20);
    s.Push(30);
    EXPECT_EQ(s.size(), 3u);
    EXPECT_EQ(s.Top(), 30);
    EXPECT_EQ(s.Pop(), 30);
    EXPECT_EQ(s.Top(), 20);
    EXPECT_EQ(s.Pop(), 20);
    EXPECT_EQ(s.Pop(), 10);
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStackTest, UnderflowOnPop) {
    TStack<int> s;
    EXPECT_THROW(s.Pop(), std::underflow_error);
}

TEST(TStackTest, UnderflowOnTop) {
    TStack<int> s;
    EXPECT_THROW(s.Top(), std::underflow_error);
}

TEST(TStackTest, ClearResetsStack) {
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.size(), 0u);
}

TEST(TStackTest, WorksWithDouble) {
    TStack<double> s;
    s.Push(1.5);
    s.Push(2.5);
    EXPECT_DOUBLE_EQ(s.Pop(), 2.5);
    EXPECT_DOUBLE_EQ(s.Pop(), 1.5);
}