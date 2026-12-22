/*тесты для вычисления арифметических выражений*/

#include <gtest.h>
#include "arithmetic.h"

typedef TPostfix<double> Post;

static double Calc(const string& s)
{
    return Post(s).calculate();
}

/*Сообщение об ошибках для выражения*/
static string Err(const string& s)
{
    try
    {
        Post p(s);
    }
    catch (const invalid_argument& e)
    {
        return e.what();
    }
    return "";
}

static bool Has(const string& msg, int pos)                              /*msg.find ищет подстроку в msg, если нашёл, возвращает индекс начала совпадения*/
{                                                                        /*если не нашел, то возвращает npos*/
    return msg.find("position " + to_string(pos) + ":") != string::npos; /*!= string::npos превращает результат в bool*/
}

/*Количество найденных ошибок*/
static int Count(const string& msg)
{
    int n = 0;
    for (size_t p = msg.find("Error at position"); p != string::npos; p = msg.find("Error at position", p + 1)) /*шаг p = msg.find("Error at position", p + 1) ищет следующее вхождение, начиная с позиции p+1*/
        n++;
    return n;
}

TEST(TPostfix, keeps_infix)
{
    EXPECT_EQ("a+b", Post("a+b").GetInf());
}

TEST(TPostfix, converts_with_priorities)
{
    EXPECT_EQ("a b c * +", Post("a+b*c").GetPost());
    EXPECT_EQ("a b + c *", Post("(a+b)*c").GetPost());
    EXPECT_EQ("a b - c -", Post("a-b-c").GetPost());
}

TEST(TPostfix, converts_unary_minus)
{
    EXPECT_EQ("a ~", Post("-a").GetPost());
    EXPECT_EQ("a b c + ~ *", Post("a*(-(b+c))").GetPost());
}

TEST(TPostfix, calculates_four_operations)
{
    EXPECT_DOUBLE_EQ(5.0, Calc("2+3"));
    EXPECT_DOUBLE_EQ(-1.0, Calc("2-3"));
    EXPECT_DOUBLE_EQ(6.0, Calc("2*3"));
    EXPECT_DOUBLE_EQ(1.5, Calc("3/2"));
}

TEST(TPostfix, calculates_complex_expression)
{
    EXPECT_DOUBLE_EQ(7.0, Calc(" 1 + 2 * (3 + 1) - 4 / 2 "));
    EXPECT_DOUBLE_EQ(1.0, Calc("8/4/2"));
    EXPECT_DOUBLE_EQ(0.75, Calc(".5+0.25"));
}

TEST(TPostfix, calculates_unary_minus)
{
    EXPECT_DOUBLE_EQ(-6.0, Calc("-2*3"));
    EXPECT_DOUBLE_EQ(1.0, Calc("-2+3"));
    EXPECT_DOUBLE_EQ(-6.0, Calc("2*(-3)"));
    EXPECT_DOUBLE_EQ(5.0, Calc("-(-5)"));
}

TEST(TPostfix, finds_variables_without_repeats)
{
    Post p("x*x+y1-x");
    EXPECT_EQ("x y1", p.GetOperand());
    EXPECT_EQ(2, p.GetVarCount());
}

TEST(TPostfix, calculates_with_variables)
{
    Post p("x*x+y1-x");
    double values[] = { 3.0, 1.0 };
    EXPECT_DOUBLE_EQ(7.0, p.calculate(values));
}

TEST(TPostfix, variable_can_have_several_letters)
{
    Post p("ab+c");
    EXPECT_EQ("ab c", p.GetOperand());
}

TEST(TPostfix, throws_if_values_are_not_given)
{
    EXPECT_THROW(Post("a+1").calculate(nullptr), invalid_argument);
}

TEST(TPostfix, throws_on_division_by_zero)
{
    EXPECT_THROW(Calc("1/(2-2)"), runtime_error);
}

TEST(TPostfix, throws_on_incorrect_expression)
{
    EXPECT_THROW(Post("1+"), invalid_argument);
}

TEST(TPostfix, detects_empty_expression)
{
    EXPECT_TRUE(Has(Err(""), 1));
    EXPECT_TRUE(Has(Err("   "), 1));
}

TEST(TPostfix, detects_bracket_errors)
{
    EXPECT_TRUE(Has(Err("(a+b"), 1));
    EXPECT_TRUE(Has(Err("a+b)"), 4));
    std::string m = Err("((a");
    EXPECT_TRUE(Has(m, 1) && Has(m, 2));
    EXPECT_EQ(2, Count(m));
    EXPECT_LT(m.find("position 1:"), m.find("position 2:"));
    EXPECT_EQ(1, Count(Err(")a")));
    EXPECT_TRUE(Has(Err("()"), 2));
    EXPECT_TRUE(Has(Err(")"), 1));
}

TEST(TPostfix, detects_missing_operand)
{
    EXPECT_TRUE(Has(Err("a+"), 2));
    EXPECT_TRUE(Has(Err("a+*b"), 3));
    EXPECT_TRUE(Has(Err("*a"), 1));
    EXPECT_TRUE(Has(Err("a*-b"), 3));
}

TEST(TPostfix, detects_missing_operation)
{
    EXPECT_TRUE(Has(Err("a b"), 3));
    EXPECT_TRUE(Has(Err("2(3)"), 2));
    EXPECT_TRUE(Has(Err("2x"), 2));
    EXPECT_TRUE(Has(Err("(a)b"), 4));
}

TEST(TPostfix, detects_wrong_symbols_and_numbers)
{
    std::string m = Err("a$b#");
    EXPECT_TRUE(Has(m, 2) && Has(m, 4));
    EXPECT_EQ(2, Count(m));
    EXPECT_TRUE(Has(Err("1+2.3.4"), 6));
    EXPECT_TRUE(Has(Err("."), 1));
}

TEST(TPostfix, detects_dot_at_the_end_of_number)
{
    EXPECT_TRUE(Has(Err("12.+5"), 3));
    EXPECT_TRUE(Has(Err("3.+x"), 2));
    EXPECT_TRUE(Has(Err("(2.)+1"), 3));
}


TEST(TPostfix, does_not_hang_on_unknown_symbol)
{
    EXPECT_TRUE(Has(Err("2 # 3"), 3));
}

TEST(TPostfix, groups_invalid_symbols_in_one_error)
{
    std::string m = Err("a+зж");
    EXPECT_TRUE(Has(m, 3));
    EXPECT_EQ(1, Count(m));
}

TEST(TPostfix, reports_unclosed_bracket_together_with_other_errors)
{
    std::string m = Err("(a+*b");
    EXPECT_TRUE(Has(m, 4));
    EXPECT_TRUE(Has(m, 1));
    EXPECT_EQ(2, Count(m));
}

TEST(TPostfix, comma_is_not_a_decimal_separator)
{
    EXPECT_TRUE(Has(Err("1,5+1"), 2));
}

TEST(TPostfix, works_with_int)
{
    EXPECT_EQ(14, TPostfix<int>("2+3*4").calculate());
    EXPECT_EQ(3, TPostfix<int>("7/2").calculate());
    int values[] = { 5 };
    EXPECT_EQ(-5, TPostfix<int>("-x").calculate(values));
    EXPECT_THROW(TPostfix<int>("1/(2-2)").calculate(), runtime_error);
}

TEST(TPostfix, works_with_float)
{
    EXPECT_FLOAT_EQ(2.5f, TPostfix<float>("(1+4)/2").calculate());
}

TEST(TPostfix, copy_is_independent)
{
    Post a("x+1");
    double values[] = { 2.0 };
    {
        Post b(a);
        EXPECT_EQ(a.GetPost(), b.GetPost());
        EXPECT_EQ(a.GetOperand(), b.GetOperand());
        EXPECT_DOUBLE_EQ(3.0, b.calculate(values));
    }   /*b уничтожен, a должен остаться целым*/
    EXPECT_DOUBLE_EQ(3.0, a.calculate(values));
}

TEST(TPostfix, can_assign)
{
    Post a("x*2");
    Post b("1+1");
    b = a;
    double values[] = { 4.0 };
    EXPECT_EQ("x", b.GetOperand());
    EXPECT_DOUBLE_EQ(8.0, b.calculate(values));
    EXPECT_EQ("x 2 *", a.GetPost());
}

TEST(TPostfix, can_assign_to_itself)
{
    Post a("3*(1+1)");
    Post& ref = a;
    a = ref;
    EXPECT_DOUBLE_EQ(6.0, a.calculate());
}