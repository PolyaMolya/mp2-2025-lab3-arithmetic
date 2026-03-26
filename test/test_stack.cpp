#include <gtest/gtest.h>
#include "stack.h"


TEST(TStack, pushSingleElement) {
    TStack<int> s;
    s.push(10);
    EXPECT_EQ(s.top(), 10);
}

TEST(TStack, pushMultipleElements) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.top(), 3);
    EXPECT_EQ(s.size(), 3);
}


TEST(TStack, popRemoveTopElement) {
    TStack<int> s;
    s.push(1);
    s.push(2);

    s.pop();
    EXPECT_EQ(s.top(), 1);
}


TEST(TStack, emptyInitiallyTrue) {
    TStack<int> s;
    EXPECT_TRUE(s.empty());
}

TEST(TStack, emptyAfterPushFalse) {
    TStack<int> s;
    s.push(5);
    EXPECT_FALSE(s.empty());
}


TEST(TStack, sizeInitiallyZero) {
    TStack<int> s;
    EXPECT_EQ(s.size(), 0);
}

TEST(TStack, sizeAfterPushTwoElements) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.size(), 2);
}


TEST(TStack, clearAllElementsRemoved) {
    TStack<int> s;
    s.push(1);
    s.push(2);

    s.clear();

    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);
}


TEST(TStack, popFromEmptyThrows) {
    TStack<int> s;
    EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(TStack, topFromEmptyThrows) {
    TStack<int> s;
    EXPECT_THROW(s.top(), std::underflow_error);
}


TEST(TStack, copyConstructorCreatesIndependentStack) {
    TStack<int> s1;
    s1.push(1);
    s1.push(2);

    TStack<int> s2(s1);

    EXPECT_EQ(s2.top(), 2);
    EXPECT_EQ(s2.size(), 2);

    s2.pop();
    EXPECT_EQ(s1.size(), 2); 
}


TEST(TStack, assignOperatorCreatesIndependentStack) {
    TStack<int> s1;
    s1.push(5);
    s1.push(10);

    TStack<int> s2;
    s2 = s1;

    EXPECT_EQ(s2.top(), 10);
    EXPECT_EQ(s2.size(), 2);

    s2.pop();
    EXPECT_EQ(s1.size(), 2); 
}


TEST(TStack, resizeAutomaticallyExpandsCapacity) {
    TStack<int> s(2); 
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.size(), 3);
    EXPECT_EQ(s.top(), 3);
}