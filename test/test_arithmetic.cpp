#include "arithmetic.h"
#include <gtest.h>

TEST(TArithmetic, SimpleAddition) {
    TArithmetic expr("2+3");
    EXPECT_DOUBLE_EQ(expr.calculate(), 5.0);
}

TEST(TArithmetic, PriorityMultiplication) {
    TArithmetic expr("2+3*4");
    EXPECT_DOUBLE_EQ(expr.calculate(), 14.0);
}

TEST(TArithmetic, Brackets) {
    TArithmetic expr("(2+3)*4");
    EXPECT_DOUBLE_EQ(expr.calculate(), 20.0);
}

TEST(TArithmetic, FloatingPoint) {
    TArithmetic expr("3.14*2");
    EXPECT_DOUBLE_EQ(expr.calculate(), 6.28);
}

TEST(TArithmetic, Power) {
    TArithmetic expr("2^3");
    EXPECT_DOUBLE_EQ(expr.calculate(), 8.0);
}

TEST(TArithmetic, Variables) {
    TArithmetic expr("a+b*c");
    expr.setVariable('a', 2);
    expr.setVariable('b', 3);
    expr.setVariable('c', 4);
    EXPECT_DOUBLE_EQ(expr.calculate(), 14.0);
}

TEST(TArithmetic, MixedExpression) {
    TArithmetic expr("2+x*3");
    expr.setVariable('x', 5);
    EXPECT_DOUBLE_EQ(expr.calculate(), 17.0);
}

TEST(TArithmetic, UnaryMinus) {
    TArithmetic expr("-5+3");
    EXPECT_DOUBLE_EQ(expr.calculate(), -2.0);
}

TEST(TArithmetic, UnaryMinusInBrackets) {
    TArithmetic expr("(-5+3)*2");
    EXPECT_DOUBLE_EQ(expr.calculate(), -4.0);
}

TEST(TArithmetic, InvalidCharacter) {
    TArithmetic expr("2+3@4");
    EXPECT_THROW(expr.toPostfix(), std::runtime_error);
}

TEST(TArithmetic, UnmatchedBracket) {
    TArithmetic expr("(2+3");
    EXPECT_THROW(expr.toPostfix(), std::runtime_error);
}

TEST(TArithmetic, TwoOperators) {
    TArithmetic expr("2++3");
    EXPECT_THROW(expr.toPostfix(), std::runtime_error);
}

TEST(TArithmetic, DivisionByZero) {
    TArithmetic expr("5/0");
    EXPECT_THROW(expr.calculate(), std::runtime_error);
}

TEST(TArithmetic, UndefinedVariable) {
    TArithmetic expr("a+b");
    expr.setVariable('a', 5);
    EXPECT_THROW(expr.calculate(), std::runtime_error);
}

TEST(Main_Arithmetic, SimpleExpressionFlow) {
    std::string input = "2+3*4";
    TArithmetic calc(input);
    std::string postfix = calc.toPostfix();
    double result = calc.calculate();
    EXPECT_DOUBLE_EQ(result, 14.0);
}

TEST(Main_Arithmetic, VariablesFlow) {
    std::string input = "a+b*c";
    TArithmetic calc(input);
    calc.setVariable('a', 2);
    calc.setVariable('b', 3);
    calc.setVariable('c', 4);
    std::string postfix = calc.toPostfix();
    double result = calc.calculate();
    EXPECT_DOUBLE_EQ(result, 14.0);
}

TEST(Main_Arithmetic, CheckBeforeVariables) {
    std::string input = ")a+7";
    TArithmetic calc(input);
    EXPECT_THROW(calc.toPostfix(), std::runtime_error);
}

TEST(Main_Arithmetic, ChangeExpression) {
    TArithmetic calc("2+3");
    EXPECT_DOUBLE_EQ(calc.calculate(), 5.0);
    
    calc.setInfix("5*6");
    EXPECT_DOUBLE_EQ(calc.calculate(), 30.0);
}

TEST(Main_Arithmetic, WithSpaces) {
    std::string input = "2 + 3 * 4";
    TArithmetic calc(input);
    EXPECT_DOUBLE_EQ(calc.calculate(), 14.0);
}

TEST(Main_Arithmetic, ComplexExpression) {
    std::string input = "(a+2)*b";
    TArithmetic calc(input);
    calc.setVariable('a', 3);
    calc.setVariable('b', 4);
    EXPECT_DOUBLE_EQ(calc.calculate(), 20.0);
}
