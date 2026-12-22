/*тесты для стека*/

#include "stack.h"
#include <gtest.h>

TEST(TStack, new_stack_is_empty)
{
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0, s.Getsize());
}

TEST(TStack, throws_on_non_positive_size)
{
    EXPECT_THROW(TStack<int> s(0), invalid_argument);
    EXPECT_THROW(TStack<int> s(-5), invalid_argument);
}

TEST(TStack, pops_in_reverse_order)
{
    TStack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(2, s.pop());
    EXPECT_EQ(1, s.pop());
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, top_does_not_remove_element)
{
    TStack<int> s;
    s.push(7);
    EXPECT_EQ(7, s.top());
    EXPECT_EQ(1, s.Getsize());
}

TEST(TStack, throws_on_pop_and_top_of_empty_stack)
{
    TStack<int> s;
    EXPECT_THROW(s.pop(), out_of_range);
    EXPECT_THROW(s.top(), out_of_range);
}

TEST(TStack, grows_when_full)
{
    TStack<int> s(1);
    for (int i = 0; i < 100; i++)
        s.push(i);
    EXPECT_EQ(100, s.Getsize());
    for (int i = 99; i >= 0; i--)
        EXPECT_EQ(i, s.pop());
}

TEST(TStack, can_push_own_top_when_full)
{
    TStack<int> s(1);
    s.push(5);
    s.push(s.top());
    EXPECT_EQ(5, s.pop());
}

TEST(TStack, copy_is_independent)
{
    TStack<int> a;
    a.push(1);
    TStack<int> b(a);
    b.push(2);
    EXPECT_EQ(1, a.Getsize());
    EXPECT_EQ(2, b.Getsize());
}

TEST(TStack, can_assign)
{
    TStack<int> a, b(1);
    a.push(1);
    a.push(2);
    b = a;
    a.pop();
    EXPECT_EQ(2, b.Getsize());
    EXPECT_EQ(2, b.top());
}

TEST(TStack, can_assign_to_itself)
{
    TStack<int> a;
    a.push(3);
    TStack<int>& ref = a;
    a = ref;
    EXPECT_EQ(3, a.top());
}

TEST(TStack, clear_makes_stack_empty)
{
    TStack<int> s;
    s.push(1);
    s.clear();
    EXPECT_TRUE(s.IsEmpty());
}