// òåñòû äëÿ ñòåêà
#include "stack.h"
#include <gtest.h>

TEST(StackTest, ÑheckEmpty)
{
    TStack<int> stack;
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(StackTest, CheckSize)
{
    TStack<int> stack;
    EXPECT_EQ(stack.size(), 0);
}

TEST(StackTest, PushTest)
{
    TStack<int> stack;
    stack.push(10);
    EXPECT_FALSE(stack.IsEmpty());
}

TEST(StackTest, PushSize)
{
    TStack<int> stack;
    stack.push(10);
    EXPECT_EQ(stack.size(), 1);
}

TEST(StackTest, TopAfterPush)
{
    TStack<int> stack;
    stack.push(42);
    EXPECT_EQ(stack.GetTop(), 42);
}

TEST(StackTest, TopAfterPop)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.pop();
    EXPECT_EQ(stack.GetTop(), 1);
}

TEST(StackTest, PopDecreasesSize)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.pop();
    EXPECT_EQ(stack.size(), 1);
}

TEST(StackTest, CheckClear)
{
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.clear();
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(StackTest, FullTest)
{
    TStack<int> stack(2);
    stack.push(1);
    stack.push(2);
    EXPECT_TRUE(stack.IsFull());
}

TEST(StackTest, CheckResize)
{
    TStack<int> stack(2);
    stack.push(1);
    stack.push(2);
    stack.push(3);
    EXPECT_EQ(stack.size(), 3);
}

TEST(StackTest, PopFromEmpty)
{
    TStack<int> stack;
    ASSERT_ANY_THROW(stack.pop());
}

TEST(StackTest, TopFromEmpty)
{
    TStack<int> stack;
    ASSERT_ANY_THROW(stack.GetTop());
}