// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, default_constructor) {
    ASSERT_NO_THROW(TStack<int> s);
}

TEST(TStack, constructor_with_size) {
    ASSERT_NO_THROW(TStack<int> s(5));
}

TEST(TStack, constructor_with_bad_size) {
    ASSERT_ANY_THROW(TStack<int> s(-1));
    ASSERT_ANY_THROW(TStack<int> s(0));
}

TEST(TStack, push_and_pop) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(3, s.getsize());
    EXPECT_EQ(3, s.pop());
    EXPECT_EQ(2, s.pop());
    EXPECT_EQ(1, s.pop());
}

TEST(TStack, top) {
    TStack<int> s;
    s.push(10);
    s.push(20);
    EXPECT_EQ(20, s.Top());
    EXPECT_EQ(2, s.getsize());
}

TEST(TStack, reallocation) {
    TStack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(3, s.getsize());
    EXPECT_EQ(3, s.Top());
}

TEST(TStack, empty_and_full) {
    TStack<int> s(2);
    EXPECT_TRUE(s.isempty());
    s.push(1);
    s.push(2);
    EXPECT_TRUE(s.isfull());
    s.pop();
    EXPECT_FALSE(s.isfull());
    s.pop();
    EXPECT_TRUE(s.isempty());
}

TEST(TStack, clear) {
    TStack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.isempty());
    EXPECT_EQ(0, s.getsize());
}

TEST(TStack, copy_constructor) {
    TStack<int> s1;
    s1.push(1);
    s1.push(2);
    TStack<int> s2(s1);
    EXPECT_EQ(s1.getsize(), s2.getsize());
    EXPECT_EQ(s1.pop(), s2.pop());
    EXPECT_EQ(s1.pop(), s2.pop());
}

TEST(TStack, copy_constructor_independent) {
    TStack<int> s1;
    s1.push(1);
    s1.push(2);
    TStack<int> s2(s1);
    s2.pop();
    s2.push(99);
    EXPECT_EQ(2, s1.Top());
}

TEST(TStack, assignment) {
    TStack<int> s1;
    s1.push(1);
    s1.push(2);
    TStack<int> s2;
    s2 = s1;
    EXPECT_EQ(s1.getsize(), s2.getsize());
    EXPECT_EQ(s1.pop(), s2.pop());
    EXPECT_EQ(s1.pop(), s2.pop());
}

TEST(TStack, pop_from_empty) {
    TStack<int> s;
    ASSERT_ANY_THROW(s.pop());
}

TEST(TStack, top_from_empty) {
    TStack<int> s;
    ASSERT_ANY_THROW(s.Top());
}
