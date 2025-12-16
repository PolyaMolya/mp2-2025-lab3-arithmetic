// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"

TEST(test_postfix, simple_addition_conversion) {
    Postfix res("");
    std::string infix = "1 + 4 + 9";
    std::string postfix = "1 4 + 9 +";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, multiplication_before_addition_conversion) {
    Postfix res("");
    std::string infix = "5 + 8 * 6";
    std::string postfix = "5 8 6 * +";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, parentheses_conversion) {
    Postfix res("");
    std::string infix = "(5 + 8) * 6";
    std::string postfix = "5 8 + 6 *";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, decimal_numbers_conversion) {
    Postfix res("");
    std::string infix = "1.5 / 0.5";
    std::string postfix = "1.5 0.5 /";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, power_and_factorial_conversion) {
    Postfix res("");
    std::string infix = "4 ^ 3 ! - 1";
    std::string postfix = "4 3 ^ ! 1 -";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, complex_nested_expression_conversion) {
    Postfix res("");
    std::string infix = "(1 + 2) * (3 ^ (4 - 5))";
    std::string postfix = "1 2 + 3 4 5 - ^ *";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, negative_numbers_and_factorial_conversion) {
    Postfix res("");
    std::string infix = "-5 + (-8 + 6)!";
    std::string postfix = "5 ~ 8 ~ 6 + ! +";
    EXPECT_EQ(res.to_postfix(infix), postfix);
}

TEST(test_postfix, missing_closing_parenthesis_error) {
    Postfix res("");
    std::string infix = "(1 + 2 * 3";
    EXPECT_THROW(res.to_postfix(infix), std::runtime_error);
}

TEST(test_postfix, missing_opening_parenthesis_error) {
    Postfix res("");
    std::string infix = "1 + 2) * 3";
    EXPECT_THROW(res.to_postfix(infix), std::runtime_error);
}

TEST(test_postfix, invalid_character_error_hash) {
    Postfix res("");
    std::string infix = "1 # 2";
    EXPECT_THROW(res.to_postfix(infix), std::runtime_error);
}

TEST(test_postfix, invalid_character_error_at) {
    Postfix res("");
    std::string infix = "(1 + @) * 3";
    EXPECT_THROW(res.to_postfix(infix), std::runtime_error);
}

TEST(test_postfix, consecutive_operators_error) {
    EXPECT_THROW(Postfix p("1 + * 2"), std::runtime_error);
}

TEST(test_postfix, starting_with_operator_error) {
    EXPECT_THROW(Postfix p("* 1 + 2"), std::runtime_error);
}

TEST(test_postfix, addition_calculation) {
    Postfix a = "10 + 5";
    EXPECT_EQ(a.calculate(), 15.0);
}

TEST(test_postfix, subtraction_calculation) {
    Postfix b = "20 - 7";
    EXPECT_EQ(b.calculate(), 13.0);
}

TEST(test_postfix, multiplication_calculation) {
    Postfix c = "4 * 8";
    EXPECT_EQ(c.calculate(), 32.0);
}

TEST(test_postfix, division_calculation) {
    Postfix d = "10 / 4";
    EXPECT_EQ(d.calculate(), 2.5);
}

TEST(test_postfix, mixed_operations_calculation) {
    Postfix a = "5 + 8 * 6 - 2 / 2";
    EXPECT_EQ(a.calculate(), 5.0 + 48.0 - 1.0);
}

TEST(test_postfix, parentheses_calculation) {
    Postfix b = "(5 + 8) * (6 - 2)";
    EXPECT_EQ(b.calculate(), 13.0 * 4.0);
}

TEST(test_postfix, power_calculation) {
    Postfix c = "3 * 2 ^ 3";
    EXPECT_EQ(c.calculate(), 3.0 * 8.0);
}

TEST(test_postfix, decimal_calculation) {
    Postfix d = "((1.5 + 0.5) * 5) / 2";
    EXPECT_EQ(d.calculate(), (2.0 * 5.0) / 2.0);
}

TEST(test_postfix, factorial_calculation) {
    Postfix e = "-5 + (-3 + 6)!";
    EXPECT_EQ(e.calculate(), 1);
}

TEST(test_postfix, simple_factorial) {
    Postfix a = "5!";
    EXPECT_EQ(a.calculate(), 120.0);
}

TEST(test_postfix, factorial_of_expression) {
    Postfix b = "(3 + 2)!";
    EXPECT_EQ(b.calculate(), 120.0);
}

TEST(test_postfix, modulo_operation) {
    Postfix c = "10 % 3";
    EXPECT_EQ(c.calculate(), 1.0);
}

TEST(test_postfix, power_with_decimal) {
    Postfix d = "9 ^ 0.5";
    EXPECT_EQ(d.calculate(), 3.0);
}

TEST(test_postfix, division_by_zero_error) {
    Postfix p("5 / 0");
    EXPECT_THROW(p.calculate(), std::runtime_error);
}

TEST(test_postfix, modulo_by_zero_error) {
    Postfix p("10 % 0");
    EXPECT_THROW(p.calculate(), std::runtime_error);
}

TEST(test_postfix, decimal_factorial_error) {
    Postfix p("5.5!");
    EXPECT_THROW(p.calculate(), std::runtime_error);
}

TEST(test_postfix, negative_factorial_error) {
    Postfix p("(-1)!");
    EXPECT_THROW(p.calculate(), std::runtime_error);
}