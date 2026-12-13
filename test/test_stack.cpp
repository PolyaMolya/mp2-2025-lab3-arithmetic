// тесты для стека

#include "stack.h"
#include <gtest.h>
// GetCurr() возвращает индекс верхнего элемента (количество - 1)

TEST(TStack, DefaultStackIsEmpty) {
    TStack<int> s;
    EXPECT_TRUE(s.Is_empty());
}

TEST(TStack, DefaultStackHasIndexMinusOne) {
    TStack<int> s;
    EXPECT_EQ(s.GetCurr(), -1);
}

TEST(TStack, StackWithCapacityIsNotFull) {
    TStack<int> s(3);
    EXPECT_FALSE(s.Is_full());
}

TEST(TStack, IsFullAfterFillingCapacity) {
    TStack<int> s(2);
    s.push(1);
    s.push(2);
    EXPECT_TRUE(s.Is_full());
}

TEST(TStack, IsNotEmptyAfterPush) {
    TStack<int> s;
    s.push(1);
    EXPECT_FALSE(s.Is_empty());
}

TEST(TStack, TopReturnsLastPushedElement) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.top(), 2);
}

TEST(TStack, TopDoesNotRemoveElement) {
    TStack<int> s;
    s.push(1);
    s.top();
    EXPECT_EQ(s.GetCurr(), 0);
}

TEST(TStack, TopAllowsToModifyElement) {
    TStack<int> s;
    s.push(1);
    s.top() = 10;
    EXPECT_EQ(s.top(), 10);
}

TEST(TStack, PopRevealsPreviousElement) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
}

TEST(TStack, GrowsWhenFullStackGetsPush) {
    TStack<int> s(1);
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.top(), 2);
}

TEST(TStack, ReallocationKeepsOldElements) {
    TStack<int> s(1);
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_EQ(s.top(), 1);
}

TEST(TStack, TopOnEmptyStackThrows) {
    TStack<int> s;
    EXPECT_ANY_THROW(s.top());
}

TEST(TStack, PopOnEmptyStackThrows) {
    TStack<int> s;
    EXPECT_ANY_THROW(s.pop());
}

TEST(TStack, ClearMakesStackEmpty) {
    TStack<int> s;
    s.push(1);
    s.clear();
    EXPECT_TRUE(s.Is_empty());
}

TEST(TStack, CopyHasSameTopElement) {
    TStack<int> a;
    a.push(5);
    TStack<int> b(a);
    EXPECT_EQ(b.top(), 5);
}

TEST(TStack, CopyIsIndependentFromOriginal) {
    TStack<int> a;
    a.push(5);
    TStack<int> b(a);
    b.top() = 7;
    EXPECT_EQ(a.top(), 5);
}

TEST(TStack, AssignmentCopiesElements) {
    TStack<int> a;
    TStack<int> b;
    a.push(5);
    b = a;
    EXPECT_EQ(b.top(), 5);
}

TEST(TStack, AssignedStackIsIndependent) {
    TStack<int> a;
    TStack<int> b;
    a.push(5);
    b = a;
    b.top() = 7;
    EXPECT_EQ(a.top(), 5);
}
