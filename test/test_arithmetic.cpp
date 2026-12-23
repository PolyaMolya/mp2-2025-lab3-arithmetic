// тесты для вычисления арифметических выражений

#include <gtest.h>
//#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <stdexcept>
#include "arithmetic.h"

static double eval(const std::string& expr) {
    TPostfix<double> p;
    std::istringstream is(expr);
    is >> p;
    return p.calculate();
}

TEST(TPostfix, Addition) {
    EXPECT_DOUBLE_EQ(eval("2+3"), 5.0);
}

TEST(TPostfix, SubtractionKeepsOperandOrder) {
    EXPECT_DOUBLE_EQ(eval("10-4"), 6.0);
}

TEST(TPostfix, Multiplication) {
    EXPECT_DOUBLE_EQ(eval("4*5"), 20.0);
}

TEST(TPostfix, DivisionKeepsOperandOrder) {
    EXPECT_DOUBLE_EQ(eval("20/4"), 5.0);
}

TEST(TPostfix, MultiplicationHasHigherPriority) {
    EXPECT_DOUBLE_EQ(eval("2+3*4"), 14.0);
}

TEST(TPostfix, ParenthesesChangePriority) {
    EXPECT_DOUBLE_EQ(eval("(2+3)*4"), 20.0);
}

TEST(TPostfix, CommaIsDecimalSeparator) {
    EXPECT_DOUBLE_EQ(eval("1,5+1"), 2.5);
}

TEST(TPostfix, UnaryMinusBeforeNumber) {
    EXPECT_DOUBLE_EQ(eval("-5+2"), -3.0);
}

TEST(TPostfix, UnaryMinusBeforeParentheses) {
    EXPECT_DOUBLE_EQ(eval("-(2+3)"), -5.0);
}

TEST(TPostfix, BuildsPostfixString) {
    TPostfix<double> p;
    std::istringstream is("(1+2)*3");
    is >> p;
    p.calculate();
    std::ostringstream os;
    os << p;
    EXPECT_EQ(os.str(), "1 2 + 3 *");
}

TEST(TPostfix, DivisionByZeroThrows) {
    EXPECT_ANY_THROW(eval("1/0"));
}

TEST(TPostfix, EmptyExpressionThrows) {
    EXPECT_THROW(eval(""), std::runtime_error);
}

TEST(TPostfix, UnclosedParenthesisThrows) {
    EXPECT_THROW(eval("(1+2"), std::runtime_error);
}

TEST(TPostfix, ExtraClosingParenthesisThrows) {
    EXPECT_THROW(eval("1+2)"), std::runtime_error);
}

TEST(TPostfix, TrailingOperatorThrows) {
    EXPECT_THROW(eval("1+"), std::runtime_error);
}

TEST(TPostfix, TwoNumbersInRowThrow) {
    EXPECT_THROW(eval("1 2"), std::runtime_error);
}


TEST(TPostfix, UnknownSymbolThrows) {
    EXPECT_THROW(eval("2a+3"), std::runtime_error);
}

TEST(TPostfix, NumberMayStartWithDot) {
    EXPECT_DOUBLE_EQ(eval(".5+1"), 1.5);
}

TEST(TPostfix, DivisionByNegatedParentheses) {
    EXPECT_DOUBLE_EQ(eval("6/-(2)"), -3.0);
}
