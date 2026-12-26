// тесты для стека

#include "stack.h"
#include <gtest.h>



TEST(StackTest, DefaultConstructorIsEmpty) {
    stack<int> s;
    EXPECT_TRUE(s.isEmpty());
    EXPECT_FALSE(s.isFull());
    EXPECT_EQ(s.count(), 0u);
}

TEST(StackTest, ConstructorWithSizeIsEmpty) {
    stack<int> s(10);
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.count(), 0u);
}

TEST(StackTest, PushIncreasesCount) {
    stack<int> s;
    s.push(42);
    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(s.count(), 1u);

    s.push(7);
    EXPECT_EQ(s.count(), 2u);
}

TEST(StackTest, TopReturnsLastPushedAndKeepsIt) {
    stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.top(), 3);
    EXPECT_EQ(s.count(), 3u);
    EXPECT_EQ(s.top(), 3);   
}

TEST(StackTest, PopReturnsElementsInLifoOrder) {
    stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.pop(), 3);
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);

    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(s.count(), 0u);
}

TEST(StackTest, PopFromEmptyThrows) {
    stack<int> s;
    EXPECT_THROW(s.pop(), const char*);
}

TEST(StackTest, TopFromEmptyThrows) {
    stack<int> s;
    EXPECT_THROW(s.top(), const char*);
}

TEST(StackTest, ReallocatesWhenFull) {
    stack<int> s(2);
    s.push(1);
    s.push(2);
    EXPECT_TRUE(s.isFull());

    s.push(3);
    EXPECT_FALSE(s.isFull());
    EXPECT_EQ(s.count(), 3u);
    EXPECT_EQ(s.top(), 3);

    EXPECT_EQ(s.pop(), 3);
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);
    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, PushManyElementsBeyondInitialCapacity) {
    stack<int> s(1);
    for (int i = 0; i < 1000; ++i)
        s.push(i);

    EXPECT_EQ(s.count(), 1000u);
    for (int i = 999; i >= 0; --i)
        EXPECT_EQ(s.pop(), i);

    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, WorksWithStrings) {
    stack<std::string> s;
    s.push("first");
    s.push("second");

    EXPECT_EQ(s.top(), "second");
    EXPECT_EQ(s.pop(), "second");
    EXPECT_EQ(s.pop(), "first");
    EXPECT_TRUE(s.isEmpty());
}

TEST(StackTest, ZeroInitialSizeStillWorks) {
    stack<int> s(0);
    EXPECT_TRUE(s.isEmpty());
    s.push(5);
    EXPECT_EQ(s.top(), 5);
    EXPECT_EQ(s.pop(), 5);
    EXPECT_TRUE(s.isEmpty());
}