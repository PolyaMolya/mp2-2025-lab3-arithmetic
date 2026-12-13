// тесты для вычисления арифметических выражений

#include <gtest.h>
#include "arithmetic.h"
TEST(TPostfix, createvirazh) {
	ASSERT_NO_THROW(TPostfix p("(2 + 3) * 4"));
}
TEST(TPostfix, perevodtest) {
	TPostfix p("(2 + 3) * 4");
	EXPECT_EQ("2 3 + 4 * ", p.getpostfix());
}
TEST(TPostfix, plusminus) {
	TPostfix p("10 + 5 - 3");
	EXPECT_DOUBLE_EQ(12.0, p.result());
}
TEST(TPostfix, prioriteti) {
	TPostfix p("2 + 3 * 4");
	EXPECT_DOUBLE_EQ(14.0, p.result());
}
TEST(TPostfix, smenaprioritetskobki) {
	TPostfix p("(2 + 3) * 4");
	EXPECT_DOUBLE_EQ(20.0, p.result());
}
TEST(TPostfix, vlozhskobki) {
	TPostfix p("((1 + 2) * (3 + 4)) / 7");
	EXPECT_DOUBLE_EQ(3.0, p.result());
}
TEST(TPostfix, doublechisl) {
	TPostfix p("2.5 * 4 + 1.5");
	EXPECT_DOUBLE_EQ(11.5, p.result());
}
TEST(TPostfix, unarminus) {
	TPostfix p("-5 + 3");
	EXPECT_DOUBLE_EQ(-2.0, p.result());
}
TEST(TPostfix, unariskobki) {
	TPostfix p("(-5) * 2");
	EXPECT_DOUBLE_EQ(-10.0, p.result());
}
TEST(TPostfix, peremennie) {
	TPostfix p("a + b * 2");
	p.set_variable('a', 3.0);
	p.set_variable('b', 4.5);
	EXPECT_DOUBLE_EQ(12.0, p.result());
}
TEST(TPostfix, pustayastroka) {
	ASSERT_ANY_THROW(TPostfix p(""));
}
TEST(TPostfix, nezakritayaskobka) {
	ASSERT_ANY_THROW(TPostfix p("(2 + 3"));
}
TEST(TPostfix, lishnyayaskobka) {
	ASSERT_ANY_THROW(TPostfix p("2 + 3)"));
}
TEST(TPostfix, pustieskobki) {
	ASSERT_ANY_THROW(TPostfix p("()"));
}
TEST(TPostfix, dvaznakapodryad) {
	ASSERT_ANY_THROW(TPostfix p("2 + * 3"));
}
TEST(TPostfix, netznaka) {
	ASSERT_ANY_THROW(TPostfix p("2(3 + 4)"));
}
TEST(TPostfix, dvetochki) {
	ASSERT_ANY_THROW(TPostfix p("1.2.3 + 4"));
}
TEST(TPostfix, badsimvol) {
	ASSERT_ANY_THROW(TPostfix p("12 + @"));
}
TEST(TPostfix, delenienanol) {
	TPostfix p("10 / (5 - 5)");
	ASSERT_ANY_THROW(p.result());
}