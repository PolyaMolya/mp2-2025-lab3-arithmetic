// тесты для вычисления арифметических выражений
#include <gtest.h>
#include "arithmetic.h"

TEST(PostfixTest, SimpleAdd)
{
    TPostfix expr("2+2");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 4.0);
}

TEST(PostfixTest, Priority)
{
    TPostfix expr("2+3*4");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 14.0);
}

TEST(PostfixTest, Brackets)
{
    TPostfix expr("(2+3)*4");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 20.0);
}

TEST(PostfixTest, Fraction)
{
    TPostfix expr("2/5+1");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 1.4);
}

TEST(PostfixTest, DecimalNumbers)
{
    TPostfix expr("1.5+2.5");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 4.0);
}

TEST(PostfixTest, SinFunction)
{
    TPostfix expr("sin(0)");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 0.0);
}

TEST(PostfixTest, CosFunction)
{
    TPostfix expr("cos(0)");
    expr.toPostfix();
    EXPECT_DOUBLE_EQ(expr.calculate(), 1.0);
}

TEST(PostfixTest, UnclosedBracket)
{
    TPostfix expr("(2+3");
    ASSERT_ANY_THROW(expr.validate());
}

TEST(PostfixTest, UnarnyMinus)
{
    TPostfix expr("-2*-8");
    EXPECT_EQ(expr.calculate(), 16.0);
}
TEST(PostfixTest, VariablesCheck)
{
    TPostfix expr("x*3+5");
    expr.setVariable('x', 5.0);
    EXPECT_EQ(expr.calculate(), 20.0);
}
