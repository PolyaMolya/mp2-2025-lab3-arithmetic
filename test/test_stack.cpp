// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack)
{
    ASSERT_NO_THROW(TStack<int> s);
}

TEST(TStack, throws_when_capacity_is_zero)
{
    ASSERT_ANY_THROW(TStack<int> s(0));
}

TEST(TStack, new_stack_is_empty)
{
    TStack<int> s;

    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0, s.Size());
}

TEST(TStack, push_makes_stack_not_empty)
{
    TStack<int> s;
    s.Push(1);

    EXPECT_FALSE(s.IsEmpty());
    EXPECT_EQ(1, s.Size());
}

TEST(TStack, top_returns_last_element_without_removing_it)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);

    EXPECT_EQ(2, s.Top());
    EXPECT_EQ(2, s.Size());
}

TEST(TStack, pop_returns_elements_in_reverse_order)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    EXPECT_EQ(3, s.Pop());
    EXPECT_EQ(2, s.Pop());
    EXPECT_EQ(1, s.Pop());
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, throws_when_pop_from_empty_stack)
{
    TStack<int> s;

    ASSERT_THROW(s.Pop(), std::out_of_range);
}

TEST(TStack, throws_when_top_of_empty_stack)
{
    TStack<int> s;

    ASSERT_THROW(s.Top(), std::out_of_range);
}

TEST(TStack, reallocates_memory_when_full)
{
    TStack<int> s(1);
    for (int i = 0; i < 100; ++i)
        s.Push(i);

    EXPECT_EQ(100, s.Size());
    for (int i = 99; i >= 0; --i)
        EXPECT_EQ(i, s.Pop());
}

TEST(TStack, can_push_own_top_element_when_full)
{
    TStack<int> s(1);
    s.Push(7);
    s.Push(s.Top());

    EXPECT_EQ(2, s.Size());
    EXPECT_EQ(7, s.Top());
}

TEST(TStack, clear_removes_all_elements)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();

    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, copy_is_independent)
{
    TStack<int> a;
    a.Push(1);
    TStack<int> b(a);
    b.Push(2);

    EXPECT_EQ(1, a.Size());
    EXPECT_EQ(2, b.Size());
}

TEST(TStack, can_assign_stack)
{
    TStack<int> a, b;
    a.Push(5);
    b = a;
    a.Pop();

    EXPECT_EQ(1, b.Size());
    EXPECT_EQ(5, b.Top());
}

TEST(TStack, is_full_when_capacity_reached)
{
    TStack<int> s(2);
    s.Push(1);
    EXPECT_FALSE(s.IsFull());
    s.Push(2);
    EXPECT_TRUE(s.IsFull());
}