// тесты для вычисления арифметических выражений

#include <gtest.h>
#include <sstream>
#include "arithmetic.h"

//Простые операции

TEST(TPostfixCalc, add) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("1 + 2"), 3.0);
}

TEST(TPostfixCalc, sub) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("10 - 4"), 6.0);
}

TEST(TPostfixCalc, mul) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("3 * 4"), 12.0);
}

TEST(TPostfixCalc, div) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("10 / 4"), 2.5);
}

//Приоритеты

TEST(TPostfixCalc, mul_before_add) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("2 + 3 * 4"), 14.0);
}

TEST(TPostfixCalc, div_before_sub) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("10 - 8 / 2"), 6.0);
}

TEST(TPostfixCalc, left_assoc_sub) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("10 - 3 - 2"), 5.0);
}

TEST(TPostfixCalc, left_assoc_div) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("100 / 5 / 2"), 10.0);
}

//Скобки

TEST(TPostfixCalc, parentheses) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("(2 + 3) * 4"), 20.0);
}

TEST(TPostfixCalc, nested_parentheses) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("((2 + 3) * (4 - 1))"), 15.0);
}

//Унарный минус

TEST(TPostfixCalc, unary_at_start) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("-5 + 3"), -2.0);
}

TEST(TPostfixCalc, unary_after_paren) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("(-5) * 2"), -10.0);
}

TEST(TPostfixCalc, unary_after_operator) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("5 * -2"), -10.0);
}

TEST(TPostfixCalc, double_unary) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("--5"), 5.0);
}

//Дробные числа

TEST(TPostfixCalc, decimals) {
    TPostfix e;
    EXPECT_DOUBLE_EQ(e.evaluate("1.5 + 2.5"), 4.0);
}

TEST(TPostfixCalc, decimal_only) {
    TPostfix e;
    EXPECT_NEAR(e.evaluate("3.14 * 2"), 6.28, 1e-9);
}

//Переменные

TEST(TPostfixCalc, variable_single) {
    TPostfix e;
    e.set_variable("a", "5");
    EXPECT_DOUBLE_EQ(e.evaluate("a + 1"), 6.0);
}

TEST(TPostfixCalc, variable_multiple) {
    TPostfix e;
    e.set_variable("a", "2");
    e.set_variable("b", "3");
    e.set_variable("c", "4");
    EXPECT_DOUBLE_EQ(e.evaluate("a + b * c"), 14.0);
}

TEST(TPostfixCalc, variable_reused) {
    TPostfix e;
    e.set_variable("a", "3");
    EXPECT_DOUBLE_EQ(e.evaluate("a + a * 2"), 9.0);
}

TEST(TPostfixCalc, variable_long_name) {
    TPostfix e;
    e.set_variable("x1", "1");
    e.set_variable("x2", "2");
    EXPECT_DOUBLE_EQ(e.evaluate("x1 + x2"), 3.0);
}

TEST(TPostfixCalc, complex_with_vars) {
    TPostfix e;
    e.set_variable("a", "1");
    e.set_variable("b", "3");
    e.set_variable("c", "5");
    EXPECT_DOUBLE_EQ(e.evaluate("(a + b) * (c - 2) / 2"), 6.0);
}

//Ошибки

TEST(TPostfixCalc, div_by_zero) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1 / 0"), std::runtime_error);
}

TEST(TPostfixCalc, div_by_zero_variable) {
    TPostfix e;
    e.set_variable("a", "5");
    e.set_variable("b", "0");
    EXPECT_THROW(e.evaluate("a / b"), std::runtime_error);
}

TEST(TPostfixCalc, unset_variable) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("a + 1"), std::runtime_error);
}

TEST(TPostfixCalc, unbalanced_open_paren) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("(1 + 2"), std::runtime_error);
}

TEST(TPostfixCalc, unbalanced_close_paren) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1 + 2)"), std::runtime_error);
}

TEST(TPostfixCalc, invalid_character) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1 + 2 & 3"), std::runtime_error);
}

TEST(TPostfixCalc, ends_with_operator) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1 +"), std::runtime_error);
}

TEST(TPostfixCalc, starts_with_operator) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("* 1"), std::runtime_error);
}

TEST(TPostfixCalc, two_operands_in_a_row) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1 2"), std::runtime_error);
}

TEST(TPostfixCalc, double_dot) {
    TPostfix e;
    EXPECT_THROW(e.evaluate("1..2"), std::runtime_error);
}

//Постфиксная форма

TEST(TPostfixCalc, postfix_simple) {
    TPostfix e;
    e.set_variable("a", "1");
    e.set_variable("b", "2");
    e.set_variable("c", "3");
    e.evaluate("a + b * c");
    std::ostringstream oss;
    oss << e;
    EXPECT_EQ(oss.str(), "a b c * +");
}

TEST(TPostfixCalc, postfix_parens) {
    TPostfix e;
    e.set_variable("a", "1");
    e.set_variable("b", "2");
    e.set_variable("c", "3");
    e.evaluate("( a + b ) * c");
    std::ostringstream oss;
    oss << e;
    EXPECT_EQ(oss.str(), "a b + c *");
}