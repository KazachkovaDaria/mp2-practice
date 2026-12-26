#include <gtest/gtest.h>
#include "postfix_form.h"
#include <vector>

using namespace std;

TEST(ArithmeticExpression, can_get_postfix_simple_expression) {
    EXPECT_NO_THROW(ArithmeticExpression("a+b"));
}

TEST(ArithmeticExpression, can_get_postfix_complex_expression) {
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c-d/e"));
}

TEST(ArithmeticExpression, throws_when_not_enough_closing_brackets) {
    EXPECT_ANY_THROW(ArithmeticExpression("((a+b)"));
}

TEST(ArithmeticExpression, throws_when_not_enough_opening_brackets) {
    EXPECT_ANY_THROW(ArithmeticExpression("(a+b))"));
}

TEST(ArithmeticExpression, throws_when_brackets_dont_close) {
    EXPECT_ANY_THROW(ArithmeticExpression(")a+b("));
}

TEST(ArithmeticExpression, throws_when_extra_bracket) {
    EXPECT_ANY_THROW(ArithmeticExpression("(a+(b)"));
}

TEST(ArithmeticExpression, cant_use_two_operators_in_a_row) {
    EXPECT_ANY_THROW(ArithmeticExpression("a++b"));
}

TEST(ArithmeticExpression, cant_use_two_operands_in_a_row) {
    EXPECT_ANY_THROW(ArithmeticExpression("a*(b c-d)"));
}

TEST(ArithmeticExpression, cant_start_with_binary_operator) {
    EXPECT_ANY_THROW(ArithmeticExpression("*a"));
}

TEST(ArithmeticExpression, cant_end_with_an_operator) {
    EXPECT_ANY_THROW(ArithmeticExpression("a+"));
}

TEST(ArithmeticExpression, cant_use_operand_before_bracket) {
    EXPECT_ANY_THROW(ArithmeticExpression("a(b+c)"));
}

TEST(ArithmeticExpression, cant_use_operand_after_bracket) {
    EXPECT_ANY_THROW(ArithmeticExpression("(b+c)a"));
}

TEST(ArithmeticExpression, cant_use_bracket_without_operator) {
    EXPECT_ANY_THROW(ArithmeticExpression("(a+b)(c-d)"));
}

TEST(ArithmeticExpression, cant_use_operator_before_closing_bracket) {
    EXPECT_ANY_THROW(ArithmeticExpression("a*(b+c-)"));
}

TEST(ArithmeticExpression, correct_postfix_on_simple_expression) {
    ArithmeticExpression ae("a+b");
    EXPECT_EQ(ae.GetPostfix(), "a b +");
}

TEST(ArithmeticExpression, correct_postfix_with_brackets) {
    ArithmeticExpression ae("(a-b)+(c/d)");
    EXPECT_EQ(ae.GetPostfix(), "a b - c d / +");
}

TEST(ArithmeticExpression, correct_postfix_on_complex_expression) {
    ArithmeticExpression ae("(a+b)*(c-(d+e))");
    EXPECT_EQ(ae.GetPostfix(), "a b + c d e + - *");
}

TEST(ArithmeticExpression, can_find_unique_operands) {
    ArithmeticExpression ae("(a*b+c)-(a/(f-g))-((a+b)*c)");

    vector<Operand> expected = {
        Operand("a"),
        Operand("b"),
        Operand("c"),
        Operand("f"),
        Operand("g")
    };

    EXPECT_EQ(ae.GetUniqueOperands(), expected);
}

TEST(ArithmeticExpression, can_compute_on_correct_data) {
    ArithmeticExpression ae("a+b/c");

    vector<pair<Operand, double>> vars = {
        {Operand("a"), 12.0},
        {Operand("b"), 5.0},
        {Operand("c"), 2.0}
    };

    EXPECT_DOUBLE_EQ(14.5, ae.Compute(vars));
}

TEST(ArithmeticExpression, can_compute_complicated_expression) {
    ArithmeticExpression ae(
        "(a*b+c)-(a/(f-g))-((a+b)*c)"
    );

    vector<pair<Operand, double>> vars = {
        {Operand("a"), 1.0},
        {Operand("b"), 2.0},
        {Operand("c"), 3.0},
        {Operand("g"), 4.0},
        {Operand("f"), 5.0}
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), -5.0);
}

TEST(ArithmeticExpression, cant_divide_by_zero) {
    ArithmeticExpression ae("a/b");

    vector<pair<Operand, double>> vars = {
        {Operand("a"), 5.0},
        {Operand("b"), 0.0}
    };

    EXPECT_ANY_THROW(ae.Compute(vars));
}

TEST(ArithmeticExpression, correct_postfix_with_mixed_tokens) {
    ArithmeticExpression ae("a1 * b_5 + 12.25");
    vector<pair<Operand, double>> vars = {
        {Operand("a1"), 2.0},
        {Operand("b_5"), 3.0}
    };

    EXPECT_EQ("a1 b_5 * 12.25 +", ae.GetPostfix());
    EXPECT_DOUBLE_EQ(18.25, ae.Compute(vars));
}

TEST(ArithmeticExpression, distinguishes_similar_names_and_skips_constants) {
    ArithmeticExpression ae("x + x1 + X + x_1 + 12.25 + x1 - x");

    vector<Operand> expected = {
        Operand("x"), Operand("x1"), Operand("X"), Operand("x_1")
    };

    EXPECT_EQ(expected, ae.GetUniqueOperands());
}

TEST(ArithmeticExpression, negative_constant_stays_one_token) {
    ArithmeticExpression ae("-2.5 * 4");

    EXPECT_EQ("-2.5 4 *", ae.GetPostfix());
    EXPECT_DOUBLE_EQ(-10.0, ae.Compute({}));
}

TEST(ArithmeticExpression, cant_use_two_decimal_points) {
    EXPECT_ANY_THROW(ArithmeticExpression("x1 + 1.2.3"));
}

TEST(ArithmeticExpression, cant_skip_unknown_symbol) {
    EXPECT_ANY_THROW(ArithmeticExpression("x1@+2"));
}

TEST(ArithmeticExpression, unary_minus_at_start) {
    ArithmeticExpression ae("-a1 + b_2 / C");
    vector<pair<Operand, double>> vars = {
        {Operand("a1"), 12.0},
        {Operand("b_2"), 5.0},
        {Operand("C"), 2.0}
    };

    EXPECT_EQ("a1 u- b_2 C / +", ae.GetPostfix());
    EXPECT_DOUBLE_EQ(-9.5, ae.Compute(vars));
}

TEST(ArithmeticExpression, unary_minus_in_denominator) {
    ArithmeticExpression ae("a1 + b_2 / (-C)");
    vector<pair<Operand, double>> vars = {
        {Operand("a1"), 12.0},
        {Operand("b_2"), 5.0},
        {Operand("C"), 2.0}
    };

    EXPECT_EQ("a1 b_2 C u- / +", ae.GetPostfix());
    EXPECT_DOUBLE_EQ(9.5, ae.Compute(vars));
}

TEST(ArithmeticExpression, unary_minus_before_parentheses) {
    ArithmeticExpression ae("2 * -(x1 + 3)");
    vector<pair<Operand, double>> vars = { {Operand("x1"), 4.0} };

    EXPECT_EQ("2 x1 3 + u- *", ae.GetPostfix());
    EXPECT_DOUBLE_EQ(-14.0, ae.Compute(vars));
}