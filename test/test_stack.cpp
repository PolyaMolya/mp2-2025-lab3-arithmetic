// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(StackTest, initially_empty) {
    Stack<int> s(5);
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, push_makes_stack_not_empty) {
    Stack<int> s(5);
    s.push(10);
    EXPECT_FALSE(s.empty());
}

TEST(StackTest, push_increases_size) {
    Stack<int> s(5);
    s.push(10);
    EXPECT_EQ(s.size(), 1);
}

TEST(StackTest, peek_returns_top_element) {
    Stack<int> s(5);
    s.push(10);
    EXPECT_EQ(s.peek(), 10);
}

TEST(StackTest, push_updates_top) {
    Stack<int> s(5);
    s.push(10);
    s.push(20);
    EXPECT_EQ(s.peek(), 20);
}

TEST(StackTest, pop_decreases_size) {
    Stack<int> s(5);
    s.push(10);
    s.push(20);
    s.pop();
    EXPECT_EQ(s.size(), 1);
}

TEST(StackTest, pop_reveals_previous_top) {
    Stack<int> s(5);
    s.push(10);
    s.push(20);
    s.pop();
    EXPECT_EQ(s.peek(), 10);
}

TEST(StackTest, pop_last_element_makes_empty) {
    Stack<int> s(5);
    s.push(10);
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, pop_on_empty_throws) {
    Stack<int> s(2);
    EXPECT_THROW(s.pop(), std::underflow_error);
}

TEST(StackTest, peek_on_empty_throws) {
    Stack<int> s(2);
    EXPECT_THROW(s.peek(), std::underflow_error);
}

TEST(StackTest, initial_capacity) {
    Stack<int> s(2);
    EXPECT_EQ(s.capacity(), 2);
}

TEST(StackTest, stack_full_after_capacity_elements) {
    Stack<int> s(2);
    s.push(1);
    s.push(2);
    EXPECT_TRUE(s.full());
}

TEST(StackTest, push_beyond_capacity_resizes) {
    Stack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.size(), 3);
}

TEST(StackTest, capacity_doubles_after_resize) {
    Stack<int> s(2);
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(s.capacity(), 4);
}

TEST(StackTest, copy_constructor_copies_content) {
    Stack<std::string> s1(5);
    s1.push("Hello");
    s1.push("World");
    Stack<std::string> s2 = s1;
    EXPECT_EQ(s2.peek(), "World");
}

TEST(StackTest, copy_constructor_independence) {
    Stack<std::string> s1(5);
    s1.push("Hello");
    s1.push("World");
    Stack<std::string> s2 = s1;
    s2.push("Test");
    EXPECT_EQ(s1.peek(), "World");
}

TEST(StackTest, copy_assignment_copies_content) {
    Stack<std::string> s1(5);
    s1.push("Hello");
    s1.push("World");
    Stack<std::string> s3(1);
    s3 = s1;
    EXPECT_EQ(s3.peek(), "World");
}

TEST(StackTest, copy_assignment_independence) {
    Stack<std::string> s1(5);
    s1.push("Hello");
    s1.push("World");
    Stack<std::string> s3(1);
    s3 = s1;
    s3.pop();
    EXPECT_EQ(s1.peek(), "World");
}

TEST(StackTest, move_constructor_transfers_ownership) {
    Stack<int> s1(10);
    s1.push(100);
    s1.push(200);
    Stack<int> s2 = std::move(s1);
    EXPECT_EQ(s2.peek(), 200);
}

TEST(StackTest, move_constructor_empties_source) {
    Stack<int> s1(10);
    s1.push(100);
    s1.push(200);
    Stack<int> s2 = std::move(s1);
    EXPECT_EQ(s1.size(), 0);
}

TEST(StackTest, move_assignment_transfers_ownership) {
    Stack<int> s1(10);
    s1.push(100);
    s1.push(200);
    Stack<int> s3(5);
    s3 = std::move(s1);
    EXPECT_EQ(s3.peek(), 200);
}

TEST(StackTest, equal_stacks_are_equal) {
    Stack<int> s1(5);
    s1.push(1);
    s1.push(2);
    Stack<int> s2(10);
    s2.push(1);
    s2.push(2);
    EXPECT_TRUE(s1 == s2);
}

TEST(StackTest, different_stacks_are_not_equal) {
    Stack<int> s1(5);
    s1.push(1);
    s1.push(2);
    Stack<int> s3(5);
    s3.push(1);
    s3.push(3);
    EXPECT_TRUE(s1 != s3);
}

TEST(StackTest, different_size_stacks_are_not_equal) {
    Stack<int> s1(5);
    s1.push(1);
    s1.push(2);
    Stack<int> s3(5);
    s3.push(1);
    EXPECT_TRUE(s1 != s3);
}

TEST(StackTest, output_stream_formats_correctly) {
    Stack<int> s1(5);
    s1.push(1);
    s1.push(2);
    std::stringstream ss;
    ss << s1;
    EXPECT_EQ(ss.str(), "[1, 2]");
}