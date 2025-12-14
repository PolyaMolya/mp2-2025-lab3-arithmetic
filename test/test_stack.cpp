// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(StackTest, basic_operations) {
    Stack<int> s(5);

    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);

    s.push(10);
    EXPECT_FALSE(s.empty());
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(s.peek(), 10);

    s.push(20);
    EXPECT_EQ(s.size(), 2);
    EXPECT_EQ(s.peek(), 20);

    s.pop();
    EXPECT_EQ(s.size(), 1);
    EXPECT_EQ(s.peek(), 10);

    s.pop();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);
}

TEST(StackTest, underflow_overflow_test) {
    Stack<int> s(2);

    EXPECT_THROW(s.pop(), std::underflow_error);
    EXPECT_THROW(s.peek(), std::underflow_error);

    EXPECT_EQ(s.capacity(), 2);
    s.push(1);
    s.push(2); 
    EXPECT_EQ(s.full(), true);

    s.push(3);
    EXPECT_EQ(s.size(), 3);
    EXPECT_EQ(s.peek(), 3);
    EXPECT_EQ(s.capacity(), 4);
    EXPECT_EQ(s.full(), false);
}

TEST(StackTest, copy_and_assignment) {
    Stack<std::string> s1(5);
    s1.push("Hello");
    s1.push("World");

    Stack<std::string> s2 = s1;
    s2.push("Test");

    EXPECT_EQ(s1.size(), 2);
    EXPECT_EQ(s2.size(), 3);
    EXPECT_EQ(s1.peek(), "World"); 
    EXPECT_EQ(s2.peek(), "Test");

    Stack<std::string> s3(1);
    s3 = s1; 

    EXPECT_EQ(s3.size(), 2);
    EXPECT_EQ(s3.peek(), "World");
    s3.pop();
    EXPECT_EQ(s1.peek(), "World"); 
}

TEST(StackTest, move_semantics) {
    Stack<int> s1(10);
    s1.push(100);
    s1.push(200);

    Stack<int> s2 = std::move(s1);

    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s2.peek(), 200);

    EXPECT_EQ(s1.size(), 0);
    EXPECT_EQ(s1.capacity(), 0);

    Stack<int> s3(5);
    s3.push(5);
    s3 = std::move(s2);

    EXPECT_EQ(s3.size(), 2);
    EXPECT_EQ(s3.peek(), 200);

    EXPECT_EQ(s2.size(), 0);
}

TEST(StackTest, comparison_output) {
    Stack<int> s1(5);
    s1.push(1);
    s1.push(2);

    Stack<int> s2(10);
    s2.push(1);
    s2.push(2);

    Stack<int> s3(5);
    s3.push(1);
    s3.push(3); 

    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 != s2);

    EXPECT_FALSE(s1 == s3);
    EXPECT_TRUE(s1 != s3);

    s3.pop();
    EXPECT_FALSE(s1 == s3);
    EXPECT_TRUE(s1 != s3);

    std::stringstream ss;
    ss << s1;
    EXPECT_EQ(ss.str(), "[1, 2]");
}