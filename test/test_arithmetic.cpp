// тесты для вычисления арифметических выражений
#include "arithmetic.h"
#include <gtest.h>
#include <stdexcept>

static double Calculate(const std::string& s)
{
    return TPostfix(s).Calculate();
}

static std::string Errors(const std::string& s)
{
    try
    {
        TPostfix p(s);
    }
    catch (const std::invalid_argument& e)
    {
        return e.what();
    }
    return "";
}

TEST(TPostfix, can_create_from_correct_expression)
{
    ASSERT_NO_THROW(TPostfix p("a+b*(c-1)"));
}

TEST(TPostfix, keeps_infix)
{
    EXPECT_EQ("1 + 2", TPostfix("1 + 2").GetInfix());
}

TEST(TPostfix, converts_to_postfix)
{
    EXPECT_EQ("a b c * +", TPostfix("a+b*c").GetPostfix());
    EXPECT_EQ("a b + c *", TPostfix("(a+b)*c").GetPostfix());
    EXPECT_EQ("a b - c -", TPostfix("a-b-c").GetPostfix());
    EXPECT_EQ("a ~ b +", TPostfix("-a+b").GetPostfix());
}

TEST(TPostfix, calculates_operations)
{
    EXPECT_DOUBLE_EQ(5, Calculate("2+3"));
    EXPECT_DOUBLE_EQ(-1, Calculate("2-3"));
    EXPECT_DOUBLE_EQ(6, Calculate("2*3"));
    EXPECT_DOUBLE_EQ(2.5, Calculate("5/2"));
    EXPECT_DOUBLE_EQ(11.5, Calculate(" (1.5 + 2.5) * 3 - 1 / 2 "));
}

TEST(TPostfix, calculates_unary_minus)
{
    EXPECT_DOUBLE_EQ(1, Calculate("-2+3"));
    EXPECT_DOUBLE_EQ(-6, Calculate("2*(-3)"));
    EXPECT_DOUBLE_EQ(5, Calculate("-(-5)"));
}

TEST(TPostfix, calculates_with_variables)
{
    TPostfix p("x1*speed+x1");
    p.SetVariable("x1", 2);
    p.SetVariable("speed", -4);

    EXPECT_EQ(2u, p.GetVariables().size());
    EXPECT_DOUBLE_EQ(-6, p.Calculate());
}

TEST(TPostfix, throws_when_set_unknown_variable)
{
    TPostfix p("a+1");

    ASSERT_THROW(p.SetVariable("b", 1), std::invalid_argument);
}

TEST(TPostfix, throws_on_division_by_zero)
{
    ASSERT_THROW(Calculate("1/(2-2)"), std::invalid_argument);
}

TEST(TPostfix, finds_empty_expression)
{
    EXPECT_EQ("пустое выражение\n", Errors("   "));
}

TEST(TPostfix, finds_bracket_errors)
{
    EXPECT_EQ("символ 1: нет закрывающей скобки\n", Errors("(1+2"));
    EXPECT_EQ("символ 4: нет открывающей скобки\n", Errors("1+2)"));
}

TEST(TPostfix, finds_missing_operand)
{
    EXPECT_EQ("символ 3: пропущен операнд\n", Errors("1+"));
    EXPECT_EQ("символ 1: пропущен операнд\n", Errors("*1"));
    EXPECT_EQ("символ 2: пропущен операнд\n", Errors("()"));
    EXPECT_EQ("символ 3: пропущен операнд\n", Errors("2*-3"));
    EXPECT_EQ("символ 2: пропущен операнд\n", Errors("--2"));
}

TEST(TPostfix, finds_missing_operation)
{
    EXPECT_EQ("символ 3: пропущен знак операции\n", Errors("2 3"));
    EXPECT_EQ("символ 2: пропущен знак операции\n", Errors("2(1)"));
    EXPECT_EQ("символ 2: пропущен знак операции\n", Errors("2x"));
}

TEST(TPostfix, finds_invalid_symbol)
{
    EXPECT_EQ("символ 2: недопустимый символ\n", Errors("2$3"));
}

TEST(TPostfix, finds_wrong_number)
{
    EXPECT_EQ("символ 1: неверная запись числа\n", Errors("1.2.3+1"));
    EXPECT_EQ("символ 3: неверная запись числа\n", Errors("1+5."));
}

TEST(TPostfix, reports_several_errors)
{
    EXPECT_EQ("символ 3: пропущен операнд\n"
        "символ 5: нет открывающей скобки\n", Errors("1+*2)"));
}