// тесты для вычисления арифметических выражений

#include "arithmetic.h"
#include <gtest.h>

TEST(TPostfix, simple_add) {
    TPostfix p("2 + 3");
    EXPECT_DOUBLE_EQ(5.0, p.calculate());
}

TEST(TPostfix, priority) {
    TPostfix p("2 + 3 * 4");
    EXPECT_DOUBLE_EQ(14.0, p.calculate());
}

TEST(TPostfix, brackets) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_DOUBLE_EQ(20.0, p.calculate());
}

TEST(TPostfix, nested_brackets) {
    TPostfix p("((1 + 2) * (3 + 4)) / 7");
    EXPECT_DOUBLE_EQ(3.0, p.calculate());
}

TEST(TPostfix, double_numbers) {
    TPostfix p("2.5 * 4 + 1.5");
    EXPECT_DOUBLE_EQ(11.5, p.calculate());
}

TEST(TPostfix, unary_minus) {
    TPostfix p("-5 + 3");
    EXPECT_DOUBLE_EQ(-2.0, p.calculate());
}

TEST(TPostfix, unary_minus_in_brackets) {
    TPostfix p("(-5) * 2");
    EXPECT_DOUBLE_EQ(-10.0, p.calculate());
}

TEST(TPostfix, variables) {
    TPostfix p("a + b * 2");
    p.setVariable('a', 3.0);
    p.setVariable('b', 4.5);
    EXPECT_DOUBLE_EQ(12.0, p.calculate());
}

TEST(TPostfix, postfix_form) {
    TPostfix p("(2 + 3) * 4");
    EXPECT_EQ("2 3 + 4 * ", p.getPostfix());
}

TEST(TPostfix, empty_string) {
    ASSERT_ANY_THROW(TPostfix p(""));
}

TEST(TPostfix, unclosed_bracket) {
    ASSERT_ANY_THROW(TPostfix p("(2 + 3"));
}

TEST(TPostfix, extra_closing_bracket) {
    ASSERT_ANY_THROW(TPostfix p("2 + 3)"));
}

TEST(TPostfix, empty_brackets) {
    ASSERT_ANY_THROW(TPostfix p("()"));
}

TEST(TPostfix, two_operators) {
    ASSERT_ANY_THROW(TPostfix p("2 + * 3"));
}

TEST(TPostfix, missing_operator) {
    ASSERT_ANY_THROW(TPostfix p("2(3 + 4)"));
}

TEST(TPostfix, bad_number) {
    ASSERT_ANY_THROW(TPostfix p("1.2.3 + 4"));
}

TEST(TPostfix, bad_symbol) {
    ASSERT_ANY_THROW(TPostfix p("12 + @"));
}

TEST(TPostfix, division_by_zero) {
    TPostfix p("10 / (5 - 5)");
    ASSERT_ANY_THROW(p.calculate());
}
