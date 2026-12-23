// тесты для вычисления арифметических выражений

#include <gtest.h>

#include "arithmetic.h"
#include <stdexcept>

TEST(TArithmeticTest, GetInfix) {
    TArithmetic ar("a+b");
    EXPECT_EQ(ar.GetInfix(), "a+b");
}

TEST(TArithmeticTest, GetOperandsUnique) {
    TArithmetic ar("a+a*b+c");
    auto ops = ar.GetOperands();
    ASSERT_EQ(ops.size(), 3u);
    EXPECT_EQ(ops[0], 'a');
    EXPECT_EQ(ops[1], 'b');
    EXPECT_EQ(ops[2], 'c');
}

TEST(TArithmeticTest, PostfixSimple) {
    TArithmetic ar("a+b*c");
    EXPECT_EQ(ar.GetPostfix(), "a b c * + ");
}

TEST(TArithmeticTest, PostfixBrackets) {
    TArithmetic ar("(a+b)*c");
    EXPECT_EQ(ar.GetPostfix(), "a b + c * ");
}

TEST(TArithmeticTest, PostfixUnaryMinus) {
    TArithmetic ar("-a+b");
    EXPECT_EQ(ar.GetPostfix(), "a ~ b + ");
}

TEST(TArithmeticTest, CalculateSimple) {
    TArithmetic ar("2+3*4");
    EXPECT_DOUBLE_EQ(ar.Calculate({}), 14.0);
}

TEST(TArithmeticTest, CalculateBrackets) {
    TArithmetic ar("(2+3)*4");
    EXPECT_DOUBLE_EQ(ar.Calculate({}), 20.0);
}

TEST(TArithmeticTest, CalculateVariables) {
    TArithmetic ar("a*(b-2)+3");
    EXPECT_DOUBLE_EQ(ar.Calculate({ {'a', 2.0}, {'b', 5.0} }), 9.0);
}

TEST(TArithmeticTest, CalculateUnaryMinusAtStart) {
    TArithmetic ar("-2+3");
    EXPECT_DOUBLE_EQ(ar.Calculate({}), 1.0);
}

TEST(TArithmeticTest, CalculateUnaryMinusAfterOperator) {
    TArithmetic ar("2*-3");
    EXPECT_DOUBLE_EQ(ar.Calculate({}), -6.0);
}

TEST(TArithmeticTest, CalculateUnaryMinusInBrackets) {
    TArithmetic ar("(-2)*3");
    EXPECT_DOUBLE_EQ(ar.Calculate({}), -6.0);
}

TEST(TArithmeticTest, DivisionByZeroThrows) {
    TArithmetic ar("5/0");
    EXPECT_THROW(ar.Calculate({}), std::domain_error);
}

TEST(TArithmeticTest, MissingVariableThrows) {
    TArithmetic ar("x+1");
    EXPECT_THROW(ar.Calculate({}), std::invalid_argument);
}

TEST(TArithmeticTest, InvalidCharacterThrows) {
    EXPECT_THROW(TArithmetic("2+$3"), std::invalid_argument);
}

TEST(TArithmeticTest, ExtraClosingBracketThrows) {
    EXPECT_THROW(TArithmetic("2+3)"), std::invalid_argument);
}

TEST(TArithmeticTest, UnclosedBracketThrows) {
    EXPECT_THROW(TArithmetic("(2+3"), std::invalid_argument);
}

TEST(TArithmeticTest, TrailingOperatorThrows) {
    TArithmetic ar("2+");
    EXPECT_THROW(ar.Calculate({}), std::invalid_argument);
}