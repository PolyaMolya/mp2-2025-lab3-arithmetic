#include <gtest.h>
#include "../include/arithmetic.h"

TEST(ArithmeticTest, BasicAndPrecedence) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("25*3").Calculate(), 75.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("2+3*4").Calculate(), 14.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("20-12/3").Calculate(), 16.0);
}

TEST(ArithmeticTest, ColonDivisionAndFloats) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("20:4").Calculate(), 5.0);
    EXPECT_NEAR(ArithmeticExpression("1.5 + 2.25").Calculate(), 3.75, 1e-12);
    EXPECT_NEAR(ArithmeticExpression("7 / 2").Calculate(), 3.5, 1e-12);
}

TEST(ArithmeticTest, ParenthesesAndSpaces) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("((2+3)*(4-(1+1)))").Calculate(), 10.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("  ( 10 + 5 ) : 3  ").Calculate(), 5.0);
}

TEST(ArithmeticTest, RepeatedCalculateDoesNotCorruptOpz) {
    ArithmeticExpression expr("6 * (2 + 3)");
    EXPECT_DOUBLE_EQ(expr.Calculate(), 30.0);
    EXPECT_DOUBLE_EQ(expr.Calculate(), 30.0);
}

TEST(ArithmeticTest, VariablesSingleAndRepeated) {
    ArithmeticExpression expr("x + x * 2");
    ASSERT_EQ(expr.dict.GetSize(), 1u);

    expr.dict.Set("x", 3.0);
    EXPECT_DOUBLE_EQ(expr.Calculate(), 9.0);

    expr.dict.Set("x", 5.0);
    EXPECT_DOUBLE_EQ(expr.Calculate(), 15.0);
}

TEST(ArithmeticTest, VariablesMultipleAndRecalculate) {
    ArithmeticExpression expr("(a + b) : c");
    ASSERT_EQ(expr.dict.GetSize(), 3u);

    expr.dict.Set("a", 4.0);
    expr.dict.Set("b", 6.0);
    expr.dict.Set("c", 2.0);
    EXPECT_DOUBLE_EQ(expr.Calculate(), 5.0);

    expr.dict.Set("c", 4.0);
    EXPECT_DOUBLE_EQ(expr.Calculate(), 2.5);
}

TEST(ArithmeticTest, VariablesDefaultValueWhenUnset) {
    ArithmeticExpression expr("2 + a");
    EXPECT_DOUBLE_EQ(expr.Calculate(), 2.0);
}

TEST(ArithmeticTest, SyntaxAndRuntimeErrorsThrow) {
    EXPECT_THROW(ArithmeticExpression(""), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("   "), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("1.2.3 + 1"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("1. + 2"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("(2 + 3"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("2 + 3)"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("()"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("2 + * 3"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("+5"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("-5"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("2 3"), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("2(3+4)"), std::runtime_error);

    EXPECT_THROW(ArithmeticExpression("10 / 0").Calculate(), std::runtime_error);
    EXPECT_THROW(ArithmeticExpression("10 : (5 - 5)").Calculate(), std::runtime_error);

    ArithmeticExpression div_by_var("10 / x");
    div_by_var.dict.Set("x", 0.0);
    EXPECT_THROW(div_by_var.Calculate(), std::runtime_error);
}
