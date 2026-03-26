#include <gtest/gtest.h>
#include "arithmetic.h"


TEST(Postfix, simpleAddition) {
    TPostfix p("2+3");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_EQ(p.getPostfixString(), "2 3 + ");
    EXPECT_DOUBLE_EQ(p.calculate(), 5);
}

TEST(Postfix, priorityMultiplication) {
    TPostfix p("2+3*4");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_EQ(p.getPostfixString(), "2 3 4 * + ");
    EXPECT_DOUBLE_EQ(p.calculate(), 14);
}

TEST(Postfix, expressionWithBrackets) {
    TPostfix p("(2+3)*4");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_EQ(p.getPostfixString(), "2 3 + 4 * ");
    EXPECT_DOUBLE_EQ(p.calculate(), 20);
}

TEST(Postfix, complexExpression) {
    TPostfix p("10+2*6");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_DOUBLE_EQ(p.calculate(), 22);
}

TEST(Postfix, simpleDivision) {
    TPostfix p("8/2");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_DOUBLE_EQ(p.calculate(), 4);
}

TEST(Postfix, simplePower) {
    TPostfix p("2^3");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_DOUBLE_EQ(p.calculate(), 8);
}


TEST(Postfix, expressionWithSpaces) {
    TPostfix p(" 3 + 4 * 2 ");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_DOUBLE_EQ(p.calculate(), 11);
}


TEST(Postfix, invalidCharacterThrows) {
    TPostfix p("2 + $");
    EXPECT_THROW(p.tokenize(), std::runtime_error);
}


TEST(Postfix, throwsOnMissingClosingBracket) {
    TPostfix p("(2+3");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}

TEST(Postfix, throwsOnExtraClosingBracket) {
    TPostfix p("2+3)");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}


TEST(Postfix, doubleOperatorThrows) {
    TPostfix p("2++3");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}

TEST(Postfix, startsWithOperatorThrows) {
    TPostfix p("+2+3");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}

TEST(Postfix, endsWithOperatorThrows) {
    TPostfix p("2+3+");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}


TEST(Postfix, missingOperatorThrows) {
    TPostfix p("2 3");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}


TEST(Postfix, divisionByZeroThrows) {
    TPostfix p("5/0");
    p.tokenize();
    p.validate();
    p.toPostfix();
    EXPECT_THROW(p.calculate(), std::runtime_error);
}

TEST(Postfix, notEnoughOperandsThrows) {
    TPostfix p("+");
    p.tokenize();
    EXPECT_THROW(p.validate(), std::runtime_error);
}


TEST(Postfix, bigExpressionCalculation) {
    TPostfix p("(3+4)*2/(1-5)^2");
    p.tokenize();
    p.validate();
    p.toPostfix();

    EXPECT_DOUBLE_EQ(p.calculate(), 0.875);
}