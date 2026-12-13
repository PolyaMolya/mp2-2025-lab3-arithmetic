// тесты для стека

#include "stack.h"
#include <gtest.h>
TEST(TStack, defaultconstructor) {
	ASSERT_NO_THROW(TStack<int> st);
}
TEST(TStack, createwithpositivesize) {
	ASSERT_NO_THROW(TStack<int> st(5));
}
TEST(TStack, createwithnegativesize) {
	ASSERT_ANY_THROW(TStack<int> st(-5));
}
TEST(TStack, createwith0size) {
	ASSERT_ANY_THROW(TStack<int> st(0));
}
TEST(TStack, cangetsize) {
    TStack<int> s;
    s.push(12);
    s.push(14);
    EXPECT_EQ(2, s.getsize());
}
TEST(TStack, copyconstructor) {
    TStack<int> s1(2);
    s1.push(10);
    s1.push(20);
    TStack<int> s2(s1);
    EXPECT_EQ(s1.getsize(), s2.getsize());
    EXPECT_EQ(s1.pop(), s2.pop());
    EXPECT_EQ(s1.pop(), s2.pop());
}
TEST(TStack, pushandtop) {
    TStack<int> s;
    s.push(12);
    s.push(14);
    s.TOP();
    EXPECT_EQ(2, s.getsize());
}
TEST(TStack, pushandpop) {
    TStack<int> s;
    s.push(12);
    s.push(2);
    int a = s.pop(); int b = s.pop();
    EXPECT_EQ(a, 2);
    EXPECT_EQ(12, b);
}
TEST(TStack, pushreallocation) {
    TStack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.getsize(), 3);
}
TEST(TStack, isemptywork) {
    TStack<int> s;
    s.push(12);
    EXPECT_EQ(s.isempty(), 0);
    s.pop();
    EXPECT_EQ(s.isempty(), 1);
}
TEST(TStack, isfullwork) {
    TStack<int> s(1);
    s.push(12);
    EXPECT_EQ(s.isfull(), 1);
    s.pop();
    EXPECT_EQ(s.isfull(), 0);
}
TEST(TStack, pustoystackvspop) {
    TStack<int> s;
    ASSERT_ANY_THROW(s.pop());
}
TEST(TStack, pustoystackvstop) {
    TStack<int> s;
    ASSERT_ANY_THROW(s.TOP());
}
TEST(TStack, opravno) {
    TStack<int> s1(2);
    s1.push(10);
    s1.push(20);
    TStack<int> s2;
    s2 = s1;
    EXPECT_EQ(s1.getsize(), s2.getsize());
    EXPECT_EQ(s1.pop(), s2.pop());
    EXPECT_EQ(s1.pop(), s2.pop());
}

TEST(TStack, canclear) {
    TStack<int> s;
    s.push(10);
    s.push(20);
    s.clear();
    EXPECT_EQ(1, s.isempty());
    EXPECT_EQ(0, s.getsize());
}
TEST(TStack, copyconstructornezavisimost) {
    TStack<int> s1(2);
    s1.push(10);
    s1.push(20);
    TStack<int> s2(s1);
    s2.pop();
    s2.push(99);
    EXPECT_EQ(20, s1.TOP());
}
TEST(TStack, opravnonezavis) {
    TStack<int> s1(2);
    s1.push(10);
    s1.push(20);
    TStack<int> s2;
    s2 = s1;
    s2.pop();
    s2.push(99);
    EXPECT_EQ(20, s1.TOP());
}