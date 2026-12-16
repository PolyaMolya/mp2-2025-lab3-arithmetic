// тесты для вычисления арифметических выражений

#include "arithmetic.h"
#include <gtest.h>

TEST(Arithmetic, can_parse_decimal_number) {
    LexemList list = SplitToLexems("0.5");
    EXPECT_EQ(list.count, 1);
    EXPECT_EQ(list.data[0].type, LexemNumber);
    EXPECT_EQ(list.data[0].value, 0.5);
    free(list.data);
}

TEST(Arithmetic, leading_dot_is_error) {
    LexemList list = SplitToLexems(".5");
    EXPECT_EQ(list.data[0].type, LexemError);
    EXPECT_EQ(list.data[0].position, 0);
    free(list.data);
}

TEST(Arithmetic, underscore_is_error) {
    LexemList list = SplitToLexems("a_b");
    EXPECT_EQ(list.data[1].type, LexemError);
    EXPECT_EQ(list.data[1].position, 1);
    free(list.data);
}

TEST(Arithmetic, checks_brackets_ok) {
    LexemList list = SplitToLexems("(1 + 2)");
    CheckResult res = CheckLexems(&list);
    EXPECT_EQ(res.isValid, 1);
    free(list.data);
}

TEST(Arithmetic, detects_bad_brackets) {
    LexemList list = SplitToLexems("(1 + 2");
    CheckResult res = CheckLexems(&list);
    EXPECT_EQ(res.isValid, 0);
    EXPECT_EQ(res.errorPos, 0);
    free(list.data);
}

TEST(Arithmetic, calculates_simple_expression) {
    LexemList list = SplitToLexems("2 + 3 * 4");
    TPostfix post;
    post.ToPostfix(&list);
    EXPECT_EQ(post.Calculate(), 14.0);
    free(list.data);
}

TEST(Arithmetic, calculates_with_variable_and_unary_minus) {
    LexemList list = SplitToLexems("-x + 10");
    PeremValue v[1];
    CopyLexemText(v[0].name, "x", MaxLexemTextLen);
    v[0].value = 3.0;

    TPostfix post;
    post.ToPostfix(&list);
    EXPECT_EQ(post.Calculate(v, 1), 7.0);
    free(list.data);
}