// тесты для вычисления арифметических выражений

#include "arithmetic.h"
#include <gtest.h>

#include <cmath>
#include <stdexcept>

namespace
{
    // Позиция первой ошибки в выражении (для некорректного выражения)
    size_t FirstErrorPos(const std::string& s)
    {
        TPostfix p(s);
        EXPECT_FALSE(p.IsCorrect()) << s;
        return p.GetErrors().empty() ? static_cast<size_t>(-1) : p.GetErrors()[0].pos;
    }

    double Eval(const std::string& s)
    {
        return TPostfix(s).Calculate();
    }
}

// ---------- Корректность выражений ----------

TEST(TPostfix, can_create_postfix)
{
    ASSERT_NO_THROW(TPostfix p("a+b"));
}

TEST(TPostfix, can_get_infix)
{
    TPostfix p("a + b");
    EXPECT_EQ("a + b", p.GetInfix());
}

TEST(TPostfix, simple_expression_is_correct)
{
    EXPECT_TRUE(TPostfix("a+b").IsCorrect());
}

TEST(TPostfix, correct_expression_has_no_errors)
{
    EXPECT_TRUE(TPostfix("(a+b)*c-2.5/d").GetErrors().empty());
}

TEST(TPostfix, spaces_are_allowed)
{
    EXPECT_TRUE(TPostfix("  ( a +  b ) *\tc ").IsCorrect());
}

TEST(TPostfix, empty_expression_is_incorrect)
{
    EXPECT_FALSE(TPostfix("").IsCorrect());
    EXPECT_FALSE(TPostfix("   ").IsCorrect());
}

TEST(TPostfix, unary_minus_at_start_is_correct)
{
    EXPECT_TRUE(TPostfix("-a+b").IsCorrect());
}

TEST(TPostfix, unary_minus_after_open_bracket_is_correct)
{
    EXPECT_TRUE(TPostfix("a*(-b)").IsCorrect());
}

TEST(TPostfix, unary_minus_after_operator_is_incorrect)
{
    EXPECT_FALSE(TPostfix("a*-b").IsCorrect());
    EXPECT_EQ(2u, FirstErrorPos("a*-b"));
}

TEST(TPostfix, double_unary_minus_is_incorrect)
{
    EXPECT_FALSE(TPostfix("--a").IsCorrect());
    EXPECT_EQ(1u, FirstErrorPos("--a"));
}

TEST(TPostfix, unary_plus_is_incorrect)
{
    EXPECT_FALSE(TPostfix("+a").IsCorrect());
    EXPECT_EQ(0u, FirstErrorPos("+a"));
}

TEST(TPostfix, invalid_character_is_reported_with_position)
{
    EXPECT_EQ(2u, FirstErrorPos("a $ b"));
    EXPECT_EQ(3u, FirstErrorPos("a+b#"));
}

TEST(TPostfix, all_invalid_characters_are_reported)
{
    TPostfix p("a+b$+c#");
    ASSERT_EQ(2u, p.GetErrors().size());
    EXPECT_EQ(3u, p.GetErrors()[0].pos);
    EXPECT_EQ(6u, p.GetErrors()[1].pos);
}

TEST(TPostfix, missing_operand_between_operators)
{
    EXPECT_EQ(2u, FirstErrorPos("a+*b"));
}

TEST(TPostfix, missing_operand_at_the_end)
{
    EXPECT_EQ(2u, FirstErrorPos("a+"));
}

TEST(TPostfix, missing_operand_at_the_start)
{
    EXPECT_EQ(0u, FirstErrorPos("*a"));
}

TEST(TPostfix, missing_operator_between_operands)
{
    EXPECT_EQ(2u, FirstErrorPos("a b"));
    EXPECT_EQ(2u, FirstErrorPos("2 3"));
}

TEST(TPostfix, missing_operator_before_open_bracket)
{
    EXPECT_EQ(1u, FirstErrorPos("2(b+c)"));
}

TEST(TPostfix, missing_operator_after_close_bracket)
{
    EXPECT_EQ(5u, FirstErrorPos("(a+b)c"));
}

TEST(TPostfix, empty_brackets_are_incorrect)
{
    EXPECT_EQ(1u, FirstErrorPos("()"));
}

TEST(TPostfix, operator_before_close_bracket_is_incorrect)
{
    EXPECT_EQ(3u, FirstErrorPos("(a+)"));
}

TEST(TPostfix, unclosed_bracket_is_reported_with_its_position)
{
    EXPECT_EQ(0u, FirstErrorPos("(a+b"));
    EXPECT_EQ(2u, FirstErrorPos("a*(b+c"));
}

TEST(TPostfix, every_unclosed_bracket_is_reported)
{
    TPostfix p("((a");
    ASSERT_EQ(2u, p.GetErrors().size());
    EXPECT_EQ(0u, p.GetErrors()[0].pos);
    EXPECT_EQ(1u, p.GetErrors()[1].pos);
}

TEST(TPostfix, unmatched_close_bracket_is_reported_with_its_position)
{
    EXPECT_EQ(3u, FirstErrorPos("a+b)"));
    EXPECT_EQ(0u, FirstErrorPos(")a"));
}

TEST(TPostfix, wrong_bracket_order_is_incorrect)
{
    EXPECT_FALSE(TPostfix(")a+b(").IsCorrect());
}

TEST(TPostfix, number_with_two_dots_is_incorrect)
{
    EXPECT_EQ(0u, FirstErrorPos("1.2.3+a"));
}

TEST(TPostfix, lone_dot_is_incorrect)
{
    EXPECT_EQ(2u, FirstErrorPos("a+."));
}

TEST(TPostfix, real_numbers_are_correct)
{
    EXPECT_TRUE(TPostfix("3.14+.5*2.").IsCorrect());
}

TEST(TPostfix, unknown_function_is_incorrect)
{
    EXPECT_EQ(0u, FirstErrorPos("foo(2)"));
}

TEST(TPostfix, function_without_bracket_is_incorrect)
{
    EXPECT_EQ(0u, FirstErrorPos("sin+2"));
    EXPECT_EQ(0u, FirstErrorPos("sin"));
}

TEST(TPostfix, function_with_empty_argument_is_incorrect)
{
    EXPECT_EQ(4u, FirstErrorPos("sin()"));
}

TEST(TPostfix, errors_are_sorted_by_position)
{
    TPostfix p("(a+$)b");
    const std::vector<TError>& e = p.GetErrors();
    ASSERT_GT(e.size(), 1u);
    for (size_t i = 1; i < e.size(); i++)
        EXPECT_LE(e[i - 1].pos, e[i].pos);
}

TEST(TPostfix, error_has_message)
{
    TPostfix p("a $ b");
    ASSERT_FALSE(p.GetErrors().empty());
    EXPECT_FALSE(p.GetErrors()[0].message.empty());
}

// ---------- Постфиксная запись ----------

TEST(TPostfix, single_operand)
{
    EXPECT_EQ("a", TPostfix("a").GetPostfix());
}

TEST(TPostfix, addition)
{
    EXPECT_EQ("a b +", TPostfix("a+b").GetPostfix());
}

TEST(TPostfix, multiplication_has_priority_over_addition)
{
    EXPECT_EQ("a b c * +", TPostfix("a+b*c").GetPostfix());
    EXPECT_EQ("a b * c +", TPostfix("a*b+c").GetPostfix());
}

TEST(TPostfix, brackets_change_order)
{
    EXPECT_EQ("a b + c *", TPostfix("(a+b)*c").GetPostfix());
}

TEST(TPostfix, nested_brackets)
{
    EXPECT_EQ("a b c + * d -", TPostfix("(a*(b+c))-d").GetPostfix());
}

TEST(TPostfix, subtraction_is_left_associative)
{
    EXPECT_EQ("a b - c -", TPostfix("a-b-c").GetPostfix());
}

TEST(TPostfix, division_is_left_associative)
{
    EXPECT_EQ("a b / c /", TPostfix("a/b/c").GetPostfix());
}

TEST(TPostfix, unary_minus_is_marked_with_tilde)
{
    EXPECT_EQ("a ~", TPostfix("-a").GetPostfix());
}

TEST(TPostfix, unary_minus_binds_tighter_than_multiplication)
{
    EXPECT_EQ("a ~ b *", TPostfix("-a*b").GetPostfix());
}

TEST(TPostfix, unary_minus_after_bracket)
{
    EXPECT_EQ("a b ~ *", TPostfix("a*(-b)").GetPostfix());
}

TEST(TPostfix, unary_minus_before_bracket)
{
    EXPECT_EQ("a b + ~", TPostfix("-(a+b)").GetPostfix());
}

TEST(TPostfix, numbers_keep_their_notation)
{
    EXPECT_EQ("2.5 x *", TPostfix("2.5*x").GetPostfix());
}

TEST(TPostfix, function_goes_after_its_argument)
{
    EXPECT_EQ("x sin", TPostfix("sin(x)").GetPostfix());
}

TEST(TPostfix, function_with_expression_argument)
{
    EXPECT_EQ("a b + cos c *", TPostfix("cos(a+b)*c").GetPostfix());
}

TEST(TPostfix, nested_functions)
{
    EXPECT_EQ("x sin exp", TPostfix("exp(sin(x))").GetPostfix());
}

TEST(TPostfix, can_not_get_postfix_of_incorrect_expression)
{
    TPostfix p("a+");
    ASSERT_THROW(p.GetPostfix(), std::logic_error);
}

// ---------- Переменные ----------

TEST(TPostfix, no_variables_in_numeric_expression)
{
    EXPECT_TRUE(TPostfix("1+2").GetVariables().empty());
}

TEST(TPostfix, variables_are_listed_in_order_of_appearance)
{
    std::vector<std::string> v = TPostfix("b+a*c").GetVariables();
    ASSERT_EQ(3u, v.size());
    EXPECT_EQ("b", v[0]);
    EXPECT_EQ("a", v[1]);
    EXPECT_EQ("c", v[2]);
}

TEST(TPostfix, repeated_variable_is_listed_once)
{
    EXPECT_EQ(1u, TPostfix("a*a+a").GetVariables().size());
}

TEST(TPostfix, variable_names_can_be_long)
{
    std::vector<std::string> v = TPostfix("speed_1*time2").GetVariables();
    ASSERT_EQ(2u, v.size());
    EXPECT_EQ("speed_1", v[0]);
    EXPECT_EQ("time2", v[1]);
}

// ---------- Вычисление ----------

TEST(TPostfix, calculates_number)
{
    EXPECT_DOUBLE_EQ(5, Eval("5"));
}

TEST(TPostfix, calculates_addition)
{
    EXPECT_DOUBLE_EQ(5, Eval("2+3"));
}

TEST(TPostfix, calculates_subtraction)
{
    EXPECT_DOUBLE_EQ(-1, Eval("2-3"));
}

TEST(TPostfix, calculates_multiplication)
{
    EXPECT_DOUBLE_EQ(6, Eval("2*3"));
}

TEST(TPostfix, calculates_division)
{
    EXPECT_DOUBLE_EQ(2.5, Eval("5/2"));
}

TEST(TPostfix, respects_operator_priority)
{
    EXPECT_DOUBLE_EQ(14, Eval("2+3*4"));
}

TEST(TPostfix, respects_brackets)
{
    EXPECT_DOUBLE_EQ(20, Eval("(2+3)*4"));
}

TEST(TPostfix, subtraction_is_calculated_left_to_right)
{
    EXPECT_DOUBLE_EQ(5, Eval("10-3-2"));
}

TEST(TPostfix, division_is_calculated_left_to_right)
{
    EXPECT_DOUBLE_EQ(2, Eval("16/4/2"));
}

TEST(TPostfix, calculates_real_numbers)
{
    EXPECT_NEAR(4.64, Eval("1.5*2.2+1.34"), 1e-12);
}

TEST(TPostfix, calculates_unary_minus)
{
    EXPECT_DOUBLE_EQ(-3, Eval("-3"));
    EXPECT_DOUBLE_EQ(-6, Eval("-2*3"));
    EXPECT_DOUBLE_EQ(1, Eval("-2+3"));
    EXPECT_DOUBLE_EQ(5, Eval("2*(-3)+11"));
    EXPECT_DOUBLE_EQ(-5, Eval("-(2+3)"));
}

TEST(TPostfix, calculates_complex_expression)
{
    EXPECT_NEAR(65.0 / 3.0, Eval("(1+2)*(3+4)-(10-8)/3*(-1)"), 1e-12);
}

TEST(TPostfix, calculates_with_variables)
{
    TPostfix::TVariables v;
    v["a"] = 2;
    v["b"] = 3;
    v["c"] = 4;
    EXPECT_DOUBLE_EQ(14, TPostfix("a+b*c").Calculate(v));
    EXPECT_DOUBLE_EQ(20, TPostfix("(a+b)*c").Calculate(v));
}

TEST(TPostfix, same_expression_can_be_calculated_with_different_values)
{
    TPostfix p("x*x");
    TPostfix::TVariables v;
    v["x"] = 3;
    EXPECT_DOUBLE_EQ(9, p.Calculate(v));
    v["x"] = -4;
    EXPECT_DOUBLE_EQ(16, p.Calculate(v));
}

TEST(TPostfix, calculates_with_mixed_numbers_and_variables)
{
    TPostfix::TVariables v;
    v["x"] = 10;
    EXPECT_DOUBLE_EQ(25, TPostfix("2.5*x").Calculate(v));
}

TEST(TPostfix, throws_if_variable_value_is_not_set)
{
    ASSERT_THROW(TPostfix("a+1").Calculate(), std::runtime_error);
}

TEST(TPostfix, throws_on_division_by_zero)
{
    ASSERT_THROW(Eval("1/0"), std::domain_error);
}

TEST(TPostfix, throws_on_division_by_zero_expression)
{
    ASSERT_THROW(Eval("1/(2-2)"), std::domain_error);
}

TEST(TPostfix, can_not_calculate_incorrect_expression)
{
    ASSERT_THROW(TPostfix("2+*3").Calculate(), std::logic_error);
}

TEST(TPostfix, calculates_sin_and_cos)
{
    EXPECT_NEAR(0, Eval("sin(0)"), 1e-12);
    EXPECT_NEAR(1, Eval("cos(0)"), 1e-12);
    EXPECT_NEAR(1, Eval("sin(1)*sin(1)+cos(1)*cos(1)"), 1e-12);
}

TEST(TPostfix, calculates_tan)
{
    EXPECT_NEAR(std::tan(0.5), Eval("tan(0.5)"), 1e-12);
}

TEST(TPostfix, calculates_ln_and_exp)
{
    EXPECT_NEAR(1, Eval("ln(exp(1))"), 1e-12);
    EXPECT_NEAR(std::exp(2.0), Eval("exp(2)"), 1e-12);
}

TEST(TPostfix, calculates_sqrt_and_abs)
{
    EXPECT_DOUBLE_EQ(3, Eval("sqrt(9)"));
    EXPECT_DOUBLE_EQ(5, Eval("abs(-5)"));
}

TEST(TPostfix, calculates_function_inside_expression)
{
    EXPECT_NEAR(7, Eval("2*sqrt(16)-1"), 1e-12);
    EXPECT_NEAR(-3, Eval("-sqrt(9)"), 1e-12);
    EXPECT_NEAR(10, Eval("sqrt(1+3*5)+2*3"), 1e-12);
}

TEST(TPostfix, calculates_function_of_variable)
{
    TPostfix::TVariables v;
    v["x"] = 4;
    EXPECT_DOUBLE_EQ(2, TPostfix("sqrt(x)").Calculate(v));
}

TEST(TPostfix, throws_on_ln_of_non_positive_number)
{
    ASSERT_THROW(Eval("ln(0)"), std::domain_error);
    ASSERT_THROW(Eval("ln(-1)"), std::domain_error);
}

TEST(TPostfix, throws_on_sqrt_of_negative_number)
{
    ASSERT_THROW(Eval("sqrt(-1)"), std::domain_error);
}
