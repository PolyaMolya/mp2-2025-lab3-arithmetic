#include "stack.h"
#include <gtest.h>

TEST(TStack, CreateEmptyStack) {
    TStack<int> stack;
    EXPECT_TRUE(stack.isEmpty());
}

TEST(TStack, PushOneElement) {
    TStack<int> stack;
    stack.push(10);
    EXPECT_EQ(stack.getsize(), 1);
}

TEST(TStack, PopReturnsLastElement) {
    TStack<int> stack;
    stack.push(10);
    stack.push(20);
    EXPECT_EQ(stack.pop(), 20);
}

TEST(TStack, TopDoesNotModify) {
    TStack<int> stack;
    stack.push(10);
    stack.top();
    EXPECT_EQ(stack.getsize(), 1);
}

TEST(TStack, IsFullWhenFull) {
    TStack<int> stack(2);
    stack.push(1);
    stack.push(2);
    EXPECT_TRUE(stack.isFull());
}

TEST(TStack, ThrowsOnOverflow) {
    TStack<int> stack(2);
    stack.push(1);
    stack.push(2);
    EXPECT_THROW(stack.push(3), std::overflow_error);
}

TEST(TStack, ThrowsOnPopEmpty) {
    TStack<int> stack;
    EXPECT_THROW(stack.pop(), std::underflow_error);
}

TEST(TStack, ClearMakesEmpty) {
    TStack<int> stack;
    stack.push(1);
    stack.push(2);
    stack.clear();
    EXPECT_TRUE(stack.isEmpty());
}

TEST(TStack, CopyConstructor) {
    TStack<int> stack1;
    stack1.push(10);
    stack1.push(20);
    TStack<int> stack2(stack1);
    EXPECT_EQ(stack2.getsize(), 2);
}

TEST(TStack, CopyIndependence) {
    TStack<int> stack1;
    stack1.push(5);
    TStack<int> stack2(stack1);
    stack2.push(10);
    EXPECT_EQ(stack1.getsize(), 1);
}
