// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(MyStack, can_create_stack) {
    MyStack<int> s(5);
    EXPECT_EQ(s.IsEmpty(), true);
    EXPECT_EQ(s.StackSize(), 0);
}

TEST(MyStack, can_push_and_view_top) {
    MyStack<int> s(5);
    s.Push(42);
    EXPECT_EQ(s.TopView(), 42);
    EXPECT_EQ(s.StackSize(), 1);
}

TEST(MyStack, can_pop_element) {
    MyStack<int> s(5);
    s.Push(10);
    s.Push(20);
    EXPECT_EQ(s.Pop(), 20);
    EXPECT_EQ(s.Pop(), 10);
    EXPECT_EQ(s.IsEmpty(), true);
}

TEST(MyStack, can_expand_when_full) {
    MyStack<int> s(2);
    s.Push(1);
    s.Push(2);
    s.Push(3);
    EXPECT_EQ(s.StackSize(), 3);
    EXPECT_EQ(s.TopView(), 3);
}

TEST(MyStack, can_clear_stack) {
    MyStack<int> s(5);
    s.Push(5);
    s.ClearStack();
    EXPECT_EQ(s.IsEmpty(), true);
    EXPECT_EQ(s.StackSize(), 0);
}

TEST(MyStack, can_copy_stack) {
    MyStack<int> s1(4);
    s1.Push(7);
    MyStack<int> s2(s1);
    EXPECT_EQ(s2.TopView(), 7);
    EXPECT_EQ(s2.StackSize(), 1);
}