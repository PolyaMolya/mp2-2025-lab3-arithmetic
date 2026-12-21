// тесты для стека

#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_stack)
{
    ASSERT_NO_THROW(TStack<int> s);
}

TEST(TStack, can_create_stack_with_given_capacity)
{
    ASSERT_NO_THROW(TStack<int> s(100));
}

TEST(TStack, can_create_stack_with_zero_capacity)
{
    TStack<int> s(0);
    ASSERT_NO_THROW(s.Push(1));
    EXPECT_EQ(1, s.Top());
}

TEST(TStack, new_stack_is_empty)
{
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0u, s.Size());
}

TEST(TStack, stack_is_not_empty_after_push)
{
    TStack<int> s;
    s.Push(1);
    EXPECT_FALSE(s.IsEmpty());
}

TEST(TStack, push_increases_size)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    EXPECT_EQ(2u, s.Size());
}

TEST(TStack, top_returns_last_pushed_element)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    EXPECT_EQ(2, s.Top());
}

TEST(TStack, top_does_not_remove_element)
{
    TStack<int> s;
    s.Push(5);
    s.Top();
    EXPECT_EQ(1u, s.Size());
    EXPECT_EQ(5, s.Top());
}

TEST(TStack, pop_returns_last_pushed_element)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    EXPECT_EQ(2, s.Pop());
}

TEST(TStack, pop_decreases_size)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Pop();
    EXPECT_EQ(1u, s.Size());
}

TEST(TStack, elements_are_popped_in_reverse_order)
{
    TStack<int> s;
    for (int i = 0; i < 5; i++)
        s.Push(i);
    for (int i = 4; i >= 0; i--)
        EXPECT_EQ(i, s.Pop());
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, stack_is_empty_after_popping_all_elements)
{
    TStack<int> s;
    s.Push(1);
    s.Pop();
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, pop_from_empty_stack_throws)
{
    TStack<int> s;
    ASSERT_ANY_THROW(s.Pop());
}

TEST(TStack, top_of_empty_stack_throws)
{
    TStack<int> s;
    ASSERT_ANY_THROW(s.Top());
}

TEST(TStack, pop_from_stack_emptied_by_pops_throws)
{
    TStack<int> s;
    s.Push(1);
    s.Pop();
    ASSERT_ANY_THROW(s.Pop());
}

TEST(TStack, push_to_full_stack_reallocates_memory)
{
    TStack<int> s(2);
    ASSERT_NO_THROW({ s.Push(1); s.Push(2); s.Push(3); s.Push(4); s.Push(5); });
    EXPECT_EQ(5u, s.Size());
}

TEST(TStack, elements_are_kept_after_reallocation)
{
    TStack<int> s(1);
    for (int i = 0; i < 1000; i++)
        s.Push(i);
    for (int i = 999; i >= 0; i--)
        EXPECT_EQ(i, s.Pop());
}

TEST(TStack, can_push_top_element_of_full_stack)
{
    TStack<int> s(1);
    s.Push(7);
    ASSERT_NO_THROW(s.Push(s.Top()));
    EXPECT_EQ(7, s.Pop());
    EXPECT_EQ(7, s.Pop());
}

TEST(TStack, clear_makes_stack_empty)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0u, s.Size());
}

TEST(TStack, stack_can_be_used_after_clear)
{
    TStack<int> s;
    s.Push(1);
    s.Clear();
    s.Push(2);
    EXPECT_EQ(2, s.Top());
    EXPECT_EQ(1u, s.Size());
}

TEST(TStack, copied_stack_has_same_elements)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    TStack<int> c(s);
    EXPECT_EQ(2u, c.Size());
    EXPECT_EQ(2, c.Pop());
    EXPECT_EQ(1, c.Pop());
}

TEST(TStack, copied_stack_is_independent_of_original)
{
    TStack<int> s;
    s.Push(1);
    TStack<int> c(s);
    c.Push(2);
    c.Pop();
    c.Pop();
    EXPECT_EQ(1u, s.Size());
    EXPECT_EQ(1, s.Top());
}

TEST(TStack, can_assign_stack)
{
    TStack<int> s, d;
    s.Push(1);
    s.Push(2);
    d.Push(9);
    d = s;
    EXPECT_EQ(2u, d.Size());
    EXPECT_EQ(2, d.Pop());
    EXPECT_EQ(1, d.Pop());
}

TEST(TStack, assigned_stack_is_independent_of_original)
{
    TStack<int> s, d;
    s.Push(1);
    d = s;
    d.Push(2);
    EXPECT_EQ(1u, s.Size());
    EXPECT_EQ(1, s.Top());
}

TEST(TStack, can_assign_stack_to_itself)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    s = s;
    EXPECT_EQ(2u, s.Size());
    EXPECT_EQ(2, s.Top());
}

TEST(TStack, can_assign_smaller_stack_to_bigger_one)
{
    TStack<int> big(100), small(2);
    for (int i = 0; i < 50; i++)
        big.Push(i);
    small.Push(1);
    big = small;
    EXPECT_EQ(1u, big.Size());
    EXPECT_EQ(1, big.Top());
}

TEST(TStack, works_with_double)
{
    TStack<double> s;
    s.Push(1.5);
    s.Push(-2.25);
    EXPECT_DOUBLE_EQ(-2.25, s.Pop());
    EXPECT_DOUBLE_EQ(1.5, s.Pop());
}

TEST(TStack, works_with_const_stack)
{
    TStack<int> s;
    s.Push(3);
    const TStack<int>& cs = s;
    EXPECT_EQ(3, cs.Top());
    EXPECT_EQ(1u, cs.Size());
    EXPECT_FALSE(cs.IsEmpty());
}
