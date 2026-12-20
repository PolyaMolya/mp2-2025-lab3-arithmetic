#include "../include/stack.h"
#include <gtest.h>

TEST(StackTest, DefaultConstructedState) {
    Stack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.GetSize(), 0u);
    EXPECT_THROW(s.Pop(), std::out_of_range);
    EXPECT_THROW(s.ShowTop(), std::out_of_range);
}

TEST(StackTest, PushShowTopPop) {
    Stack<int> s;

    s.Push(10);
    EXPECT_FALSE(s.IsEmpty());
    EXPECT_EQ(s.GetSize(), 1u);
    EXPECT_EQ(s.ShowTop(), 10);

    s.Push(20);
    s.Push(30);
    EXPECT_EQ(s.GetSize(), 3u);
    EXPECT_EQ(s.ShowTop(), 30);

    EXPECT_EQ(s.Pop(), 30);
    EXPECT_EQ(s.ShowTop(), 20);
    EXPECT_EQ(s.GetSize(), 2u);

    EXPECT_EQ(s.Pop(), 20);
    EXPECT_EQ(s.Pop(), 10);
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.GetSize(), 0u);
}

TEST(StackTest, DynamicGrowthAndClean) {
    Stack<int> s;
    for (int i = 0; i < 50; ++i) {
        s.Push(i);
    }
    EXPECT_EQ(s.GetSize(), 50u);
    EXPECT_EQ(s.ShowTop(), 49);

    s.Clean();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(s.GetSize(), 0u);
    EXPECT_THROW(s.Pop(), std::out_of_range);
}

TEST(StackTest, CopyConstructor) {
    Stack<int> s1;
    s1.Push(1);
    s1.Push(2);
    s1.Push(3);

    Stack<int> s2(s1);
    EXPECT_EQ(s2.GetSize(), 3u);
    EXPECT_EQ(s2.Pop(), 3);
    EXPECT_EQ(s2.Pop(), 2);
    EXPECT_EQ(s2.Pop(), 1);
    EXPECT_TRUE(s2.IsEmpty());

    // Исходный стек не должен пострадать
    EXPECT_EQ(s1.GetSize(), 3u);
    EXPECT_EQ(s1.ShowTop(), 3);
}
