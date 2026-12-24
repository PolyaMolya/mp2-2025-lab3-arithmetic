#include <gtest.h>
#include "arithmetic.h"
// +
TEST(TPostfixTest, Addition) {
    TPostfix expression("2 + 3");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 5);
}

// -
TEST(TPostfixTest, Subtraction) {
    TPostfix expression("10 - 4");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 6);
}

// *
TEST(TPostfixTest, Multiplication) {
    TPostfix expression("3 * 4");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 12);
}

// /
TEST(TPostfixTest, Division) {
    TPostfix expression("12 / 3");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 4);
}

// приоритет умножения
TEST(TPostfixTest, OperationPriority) {
    TPostfix expression("2 + 3 * 4");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 14);
}

// ()
TEST(TPostfixTest, Parentheses) {
    TPostfix expression("(2 + 3) * 4");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 20);
}

// вложенные ()
TEST(TPostfixTest, NestedParentheses) {
    TPostfix expression("((2 + 3) * 2)");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 10);
}

// ~
TEST(TPostfixTest, UnaryMinus) {
    TPostfix expression("-5 + 3");
    EXPECT_DOUBLE_EQ(expression.Calculate(), -2);
}
// ~ перед скобками
TEST(TPostfixTest, UnaryMinusBeforeParentheses) {
    TPostfix expression("-(2 + 3)");
    EXPECT_DOUBLE_EQ(expression.Calculate(), -5);
}

// даблы
TEST(TPostfixTest, DecimalNumbers) {
    TPostfix expression("2.5 + 1.5");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 4.0);
}

// сложное выражение
TEST(TPostfixTest, ComplexExpression) {
    TPostfix expression("(10 + 5) * 2 - 8 / 4");
    EXPECT_DOUBLE_EQ(expression.Calculate(), 28);
}
// пустое выражение
TEST(TPostfixTest, EmptyExpression) {
    TPostfix expression("");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// деление на ноль
TEST(TPostfixTest, DivisionByZero) {
    TPostfix expression("10 / 0");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// лишняя )
TEST(TPostfixTest, ExtraClosingParenthesis) {
    TPostfix expression("2 + 3)");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// незакрытая скобка
TEST(TPostfixTest, MissingClosingParenthesis) {
    TPostfix expression("(2 + 3");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// 2 оператора подряд
TEST(TPostfixTest, TwoOperators) {
    TPostfix expression("2 + * 3");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// выражение заканчивается оператором
TEST(TPostfixTest, ExpressionEndsWithOperator) {
    TPostfix expression("2 +");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// 2 числа без оператора
TEST(TPostfixTest, MissingOperator) {
    TPostfix expression("2 3");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// пустые скобки
TEST(TPostfixTest, EmptyParentheses) {
    TPostfix expression("()");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// некорректный символ
TEST(TPostfixTest, InvalidCharacter) {
    TPostfix expression("2 + a");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}

// оператор в начале выражения
TEST(TPostfixTest, OperatorAtBeginning) {
    TPostfix expression("* 2 + 3");

    EXPECT_THROW(expression.Calculate(), std::runtime_error);
}