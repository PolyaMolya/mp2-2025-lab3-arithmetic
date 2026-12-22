#include <gtest.h>
#include "arithmetic.h"

TEST(TPostfix, can_create_postfix)
{
    ASSERT_NO_THROW(TPostfix("2+3"));
}

TEST(TPostfix, can_get_original_string)
{
    TPostfix postfix("2+3");
    EXPECT_EQ(postfix.getinfix(), "2+3");
}

TEST(TPostfix, can_calculate_addition)
{
    TPostfix postfix("2+3");
    EXPECT_DOUBLE_EQ(postfix.result(), 5.0);
}

TEST(TPostfix, can_calculate_subtraction)
{
    TPostfix postfix("8-3");
    EXPECT_DOUBLE_EQ(postfix.result(), 5.0);
}

TEST(TPostfix, can_calculate_multiplication)
{
    TPostfix postfix("4*5");
    EXPECT_DOUBLE_EQ(postfix.result(), 20.0);
}

TEST(TPostfix, can_calculate_division)
{
    TPostfix postfix("7/2");
    EXPECT_DOUBLE_EQ(postfix.result(), 3.5);
}

TEST(TPostfix, can_calculate_single_number)
{
    TPostfix postfix("123");
    EXPECT_DOUBLE_EQ(postfix.result(), 123.0);
}

TEST(TPostfix, can_calculate_zero)
{
    TPostfix postfix("0");
    EXPECT_DOUBLE_EQ(postfix.result(), 0.0);
}

TEST(TPostfix, multiplication_has_higher_priority)
{
    TPostfix postfix("2+3*4");
    EXPECT_DOUBLE_EQ(postfix.result(), 14.0);
}

TEST(TPostfix, division_has_higher_priority)
{
    TPostfix postfix("10-8/2");
    EXPECT_DOUBLE_EQ(postfix.result(), 6.0);
}

TEST(TPostfix, can_calculate_multiple_operations)
{
    TPostfix postfix("2+3*4-8/2");
    EXPECT_DOUBLE_EQ(postfix.result(), 10.0);
}

TEST(TPostfix, can_calculate_negative_number)
{
    TPostfix postfix("-12");
    EXPECT_DOUBLE_EQ(postfix.result(), -12.0);
}

TEST(TPostfix, can_calculate_negative_number_in_brackets)
{
    TPostfix postfix("5+(-3)");
    EXPECT_DOUBLE_EQ(postfix.result(), 2.0);
}

TEST(TPostfix, can_calculate_fractional_numbers)
{
    TPostfix postfix("2.5+3.25");
    EXPECT_DOUBLE_EQ(postfix.result(), 5.75);
}

TEST(TPostfix, can_calculate_fraction_with_zero_integer_part)
{
    TPostfix postfix("0.5+0.25");
    EXPECT_DOUBLE_EQ(postfix.result(), 0.75);
}

TEST(TPostfix, can_calculate_negative_fraction)
{
    TPostfix postfix("-0.5*4");
    EXPECT_DOUBLE_EQ(postfix.result(), -2.0);
}

TEST(TPostfix, can_calculate_fraction_with_zeros)
{
    TPostfix postfix("1.005+2");
    EXPECT_NEAR(postfix.result(), 3.005, 1e-10);
}

TEST(TPostfix, can_calculate_with_variables)
{
    TPostfix postfix("a+b*2");
    postfix.set_variable('a', 3.0);
    postfix.set_variable('b', 4.0);
    EXPECT_DOUBLE_EQ(postfix.result(), 11.0);
}

TEST(TPostfix, throws_when_dividing_by_zero)
{
    TPostfix postfix("5/0");
    ASSERT_THROW(postfix.result(), invalid_argument);
}

TEST(TPostfix, throws_when_dividing_by_zero_expression)
{
    TPostfix postfix("5/(3-3)");
    ASSERT_THROW(postfix.result(), invalid_argument);
}

TEST(TPostfix, throws_when_expression_is_empty)
{
    ASSERT_THROW(TPostfix(""), invalid_argument);
}

TEST(TPostfix, throws_when_expression_is_incomplete)
{
    ASSERT_THROW(TPostfix("12+"), invalid_argument);
}

TEST(TPostfix, throws_when_invalid_symbol)
{
    ASSERT_THROW(TPostfix("12@+3"), invalid_argument);
}

TEST(TPostfix, throws_when_two_invalid_consecutive_operators)
{
    ASSERT_THROW(TPostfix("12+*3"), invalid_argument);
}

TEST(TPostfix, throws_when_expression_starts_with_multiplication)
{
    ASSERT_THROW(TPostfix("*12"), invalid_argument);
}

TEST(TPostfix, throws_when_only_minus_is_entered)
{
    ASSERT_THROW(TPostfix("-"), invalid_argument);
}

TEST(TPostfix, throws_when_closing_bracket_is_missing)
{
    ASSERT_THROW(TPostfix("(2+3"), invalid_argument);
}

TEST(TPostfix, throws_when_opening_bracket_is_missing)
{
    ASSERT_THROW(TPostfix("2+3)"), invalid_argument);
}

TEST(TPostfix, throws_when_brackets_are_empty)
{
    ASSERT_THROW(TPostfix("()"), invalid_argument);
}

TEST(TPostfix, throws_when_operand_is_missing_inside_brackets)
{
    ASSERT_THROW(TPostfix("(2+)"), invalid_argument);
}

TEST(TPostfix, throws_when_operator_after_brackets_is_missing)
{
    ASSERT_THROW(TPostfix("(2+3)5"), invalid_argument);
}

TEST(TPostfix, throws_when_operator_before_brackets_is_missing)
{
    ASSERT_THROW(TPostfix("2(3+4)"), invalid_argument);
}

TEST(TPostfix, throws_when_fractional_part_is_missing)
{
    ASSERT_THROW(TPostfix("12."), invalid_argument);
}

TEST(TPostfix, throws_when_number_has_two_dots)
{
    ASSERT_THROW(TPostfix("12.3.4"), invalid_argument);
}

TEST(TPostfix, reports_invalid_symbol_position)
{
    try {
        TPostfix postfix("12+*5");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();
        EXPECT_NE(message.find("4"), string::npos);
    }
}

TEST(TPostfix, reports_incomplete_expression_position)
{
    try {
        TPostfix postfix("12+");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();
        EXPECT_NE(message.find("3"), string::npos);
    }
}

TEST(TPostfix, reports_missing_opening_bracket_position)
{
    try {
        TPostfix postfix("12+5)");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();
        EXPECT_NE(message.find("5"), string::npos);
    }
}

TEST(TPostfix, reports_missing_closing_bracket_position)
{
    try {
        TPostfix postfix("(12+5");
        FAIL() << "Expected invalid_argument";
    }
    catch (const invalid_argument& e) {
        string message = e.what();
        EXPECT_NE(message.find("1"), string::npos);
    }
}
//Тест, что перевод в постфиксную запись верна
TEST(TPostfix, higher_priority) {
    TPostfix p("a+b*c");
    EXPECT_EQ(p.getpostfix(), "a b c * + ");
}

TEST(TPostfix, brackets_change_order) {
    TPostfix p("(a+b)*c");
    EXPECT_EQ(p.getpostfix(), "a b + c * ");
}
TEST(TPostfix, multi_digit_numbers) {
    TPostfix p("12+345");
    EXPECT_EQ(p.getpostfix(), "12 345 + ");
}

TEST(TPostfix, real_numbers) {
    TPostfix p("1.5+x");
    EXPECT_EQ(p.getpostfix(), "1.5 x + ");
}
