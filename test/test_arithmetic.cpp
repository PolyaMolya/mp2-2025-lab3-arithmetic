// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"

TEST(test_postfix, true_postfix_form) {
    
    std::string infix1 = "1 + 4 + 9";
    std::string postfix1 = "1 4 + 9 +";
    Postfix res("");
    EXPECT_EQ(res.to_postfix(infix1), postfix1);

    std::string infix2 = "5 + 8 * 6";
    std::string postfix2 = "5 8 6 * +";
    EXPECT_EQ(res.to_postfix(infix2), postfix2);

    std::string infix3 = "(5 + 8) * 6";
    std::string postfix3 = "5 8 + 6 *";
    EXPECT_EQ(res.to_postfix(infix3), postfix3);

    std::string infix4 = "1.5 / 0.5";
    std::string postfix4 = "1.5 0.5 /";
    EXPECT_EQ(res.to_postfix(infix4), postfix4);

    std::string infix5 = "4 ^ 3 ! - 1";
    std::string postfix5 = "4 3 ^ ! 1 -";
    EXPECT_EQ(res.to_postfix(infix5), postfix5);

    std::string infix6 = "(1 + 2) * (3 ^ (4 - 5))";
    std::string postfix6 = "1 2 + 3 4 5 - ^ *";
    EXPECT_EQ(res.to_postfix(infix6), postfix6);

    std::string infix7 = "-5 + (-8 + 6)!";
    std::string postfix7 = "5 ~ 8 ~ 6 + ! +";
    EXPECT_EQ(res.to_postfix(infix7), postfix7);
}

TEST(test_postfix, false_postfix_form) {
    Postfix res("");

    std::string infix1 = "(1 + 2 * 3";
    EXPECT_THROW(res.to_postfix(infix1), std::runtime_error);

    std::string infix2 = "1 + 2) * 3";
    EXPECT_THROW(res.to_postfix(infix2), std::runtime_error);
}

TEST(test_postfix, invalid_characters) {
    Postfix res("");

    std::string infix1 = "1 # 2";
    EXPECT_THROW(res.to_postfix(infix1), std::runtime_error);

    std::string infix2 = "(1 + @) * 3";
    EXPECT_THROW(res.to_postfix(infix2), std::runtime_error);

    std::string infix3 = "1 + x";
    EXPECT_THROW(res.to_postfix(infix3), std::runtime_error);
}

TEST(test_postfix, operator_syntax_errors) {

    std::string infix1 = "1 + * 2";
    EXPECT_THROW(Postfix p(infix1), std::runtime_error);

    std::string infix2 = "* 1 + 2";
    EXPECT_THROW(Postfix p(infix2), std::runtime_error);
}

TEST(test_postfix, basic_calculations) {
    Postfix a = "10 + 5";
    EXPECT_EQ(a.calculate(), 15.0);

    Postfix b = "20 - 7";
    EXPECT_EQ(b.calculate(), 13.0, EPSILON);

    Postfix c = "4 * 8";
    EXPECT_EQ(c.calculate(), 32.0, EPSILON);

    Postfix d = "10 / 4";
    EXPECT_EQ(d.calculate(), 2.5, EPSILON);
}

TEST(test_postfix, complex_expressions) {
    Postfix a = "5 + 8 * 6 - 2 / 2";
    EXPECT_EQ(a.calculate(), 5.0 + 48.0 - 1.0);

    Postfix b = "(5 + 8) * (6 - 2)";
    EXPECT_EQ(b.calculate(), 13.0 * 4.0);

    Postfix c = "3 * 2 ^ 3";
    EXPECT_EQ(c.calculate(), 3.0 * 8.0);

    Postfix d = "((1.5 + 0.5) * 5) / 2";
    EXPECT_EQ(d.calculate(), (2.0 * 5.0) / 2.0);

    Postfix e = "-5 + (-3 + 6)!";
    EXPECT_EQ(e.calculate(), 1);
}

TEST(test_postfix, special_operators) {
    Postfix a = "5!";
    EXPECT_EQ(a.calculate(), 120.0); 

    Postfix b = "(3 + 2)!";
    EXPECT_EQ(b.calculate(), 120.0);

    Postfix c = "10 % 3";
    EXPECT_EQ(c.calculate(), 1.0);

    Postfix d = "9 ^ 0.5";
    EXPECT_EQ(d.calculate(), 3.0);
}

TEST(test_postfix, error_handling) {
    EXPECT_THROW({ Postfix p("5 / 0"); p.calculate(); }, std::runtime_error);
    EXPECT_THROW({ Postfix p("10 % 0"); p.calculate(); }, std::runtime_error);
    EXPECT_THROW({ Postfix p("5.5!"); p.calculate(); }, std::runtime_error);
    EXPECT_THROW({ Postfix p("(-1)!"); p.calculate(); }, std::runtime_error);
}