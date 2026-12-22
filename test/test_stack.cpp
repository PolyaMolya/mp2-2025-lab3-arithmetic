#include "stack.h"
#include <gtest.h>

TEST(TStack, can_create_with_positive_size)
{
    ASSERT_NO_THROW(TStack<int> st(3));
}

TEST(TStack, throws_when_size_is_non_positive)
{
    ASSERT_THROW(TStack<int> st(0), std::invalid_argument);
    ASSERT_THROW(TStack<int> st(-3), std::invalid_argument);
}

TEST(TStack, can_create_default_stack)
{
    ASSERT_NO_THROW(TStack<int> st);
}

TEST(TStack, can_get_count)
{
    TStack<int> st(4);
    EXPECT_EQ(st.Count(), 0);
}

TEST(TStack, can_get_count_after_push)
{
    TStack<int> st(4);
    st.Push(3);
    st.Push(2);
    EXPECT_EQ(st.Count(), 2);
}

TEST(TStack, can_clear_stack)
{
    TStack<int> st(3);
    st.Push(2);
    st.Clear();
    EXPECT_EQ(st.Count(), 0);
    EXPECT_EQ(st.IsEmpty(), true);
}

TEST(TStack, isempty_is_true_for_empty_stack)
{
    TStack<int> st(3);
    EXPECT_EQ(st.IsEmpty(), true);
}

TEST(TStack, isempty_is_false_for_non_empty_stack)
{
    TStack<int> st(3);
    st.Push(1);
    EXPECT_EQ(st.IsEmpty(), false);
}

TEST(TStack, top_throws_when_empty)
{
    TStack<int> st(3);
    EXPECT_THROW(st.Top(), std::underflow_error);
}

TEST(TStack, top_returns_last_element)
{
    TStack<int> st(3);
    st.Push(1);
    st.Push(5);
    EXPECT_EQ(st.Top(), 5);
}

TEST(TStack, pop_throws_when_empty)
{
    TStack<int> st(3);
    EXPECT_THROW(st.Pop(), std::underflow_error);
}

TEST(TStack, pop_returns_top_element)
{
    TStack<int> st(3);
    st.Push(1);
    EXPECT_EQ(st.Pop(), 1);
}

TEST(TStack, pop_decreases_count)
{
    TStack<int> st(3);
    st.Push(1);
    st.Push(2);
    st.Pop();
    EXPECT_EQ(st.Count(), 1);
}

TEST(TStack, can_push_with_resize)
{
    TStack<int> st(2);
    st.Push(1);
    st.Push(2);
    ASSERT_NO_THROW(st.Push(3));
    EXPECT_EQ(st.Count(), 3);
    EXPECT_EQ(st.Top(), 3);
}

TEST(TStack, copied_stack_is_independent)
{
    TStack<int> st1(3);
    st1.Push(10);
    st1.Push(20);

    TStack<int> st2(st1);
    EXPECT_EQ(st2.Count(), 2);
    EXPECT_EQ(st2.Top(), 20);

    st2.Pop();
    EXPECT_EQ(st1.Top(), 20);
    EXPECT_EQ(st2.Top(), 10);
}

TEST(TStack, assigned_stack_is_independent)
{
    TStack<int> st1(3);
    st1.Push(10);
    st1.Push(20);

    TStack<int> st2(2);
    st2 = st1;
    EXPECT_EQ(st2.Count(), 2);
    EXPECT_EQ(st2.Top(), 20);

    st2.Pop();
    EXPECT_EQ(st1.Top(), 20);
    EXPECT_EQ(st2.Top(), 10);
}

TEST(TStack, moved_stack_transfers_data)
{
    TStack<int> st1(3);
    st1.Push(10);
    st1.Push(20);

    TStack<int> st2(std::move(st1));
    EXPECT_EQ(st2.Count(), 2);
    EXPECT_EQ(st2.Top(), 20);
    EXPECT_EQ(st1.IsEmpty(), true);
}

TEST(TStack, move_assigned_stack_transfers_data)
{
    TStack<int> st1(3);
    st1.Push(10);
    st1.Push(20);

    TStack<int> st2(2);
    st2 = std::move(st1);
    EXPECT_EQ(st2.Count(), 2);
    EXPECT_EQ(st2.Top(), 20);
    EXPECT_EQ(st1.IsEmpty(), true);
}

