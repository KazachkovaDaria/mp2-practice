#include <gtest/gtest.h>
#include "postfix_form.h"
#include <vector>
#include <utility>
#include <iostream>

using namespace std;

TEST(ArithmeticExpression, can_getpostfix_simple_expression) {
    EXPECT_NO_THROW(ArithmeticExpression("a+b"));
}

TEST(ArithmeticExpression, can_getpostfix_complex_expression) {
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c-d/e"));
}

TEST(ArithmeticExpression, cant_use_incorrect_brackets) {
    EXPECT_ANY_THROW(ArithmeticExpression("((a+b)"));
    EXPECT_ANY_THROW(ArithmeticExpression("(a+b))"));
    EXPECT_ANY_THROW(ArithmeticExpression(")a+b("));
    EXPECT_ANY_THROW(ArithmeticExpression("(a+(b)"));
}

TEST(ArithmeticExpression, cant_use_two_operators_in_a_row) {
    EXPECT_ANY_THROW(ArithmeticExpression("a++b"));
}

TEST(ArithmeticExpression, cant_use_two_operands_in_a_row) {
    EXPECT_ANY_THROW(ArithmeticExpression("a*(bc-d)"));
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

TEST(ArithmeticExpression, can_start_with_unary_minus) {
    EXPECT_NO_THROW(ArithmeticExpression("-a+b*c"));
}

TEST(ArithmeticExpression, can_use_unary_minus_after_bracket) {
    EXPECT_NO_THROW(ArithmeticExpression("a*(-b+c)"));
}

TEST(ArithmeticExpression, can_get_postfix_form) {
    ArithmeticExpression ae("a+b");
    EXPECT_NO_THROW(ae.GetPostfixForm());
}

TEST(ArithmeticExpression, correct_postfix_on_simple_expression) {
    ArithmeticExpression ae("a+b");
    cout << "Infix: a+b" << endl;
    cout << "Postfix: " << ae.GetPostfixForm() << endl;
    EXPECT_EQ(ae.GetPostfixForm(), "ab+");
}

TEST(ArithmeticExpression, correct_postfix_with_brackets) {
    ArithmeticExpression ae("(a-b)+(c/d)");
    EXPECT_EQ(ae.GetPostfixForm(), "ab-cd/+");
}

TEST(ArithmeticExpression, correct_postfix_on_complex_expression) {
    ArithmeticExpression ae("(a+b)*(c-(d+e))");
    EXPECT_EQ(ae.GetPostfixForm(), "ab+cde+-*");
}

TEST(ArithmeticExpression, correct_postfix_with_unary_minus_at_beginning) {
    ArithmeticExpression ae("-a-b");
    EXPECT_EQ(ae.GetPostfixForm(), "a~b-");
}

TEST(ArithmeticExpression, correct_postfix_with_unary_minus_in_the_middle) {
    ArithmeticExpression ae("a+b/(-c*d)");
    EXPECT_EQ(ae.GetPostfixForm(), "abc~d*/+");
}

TEST(ArithmeticExpression, can_find_unique_operands) {
    ArithmeticExpression ae(
        "(a*b+c)-(a/(f-g))-((a+b)*c)"
    );

    vector<char> expected = { 'a', 'b', 'c', 'f', 'g' };

    EXPECT_EQ(ae.GetUniqueOperands(), expected);
}

TEST(ArithmeticExpression, can_compute_on_correct_data) {
    ArithmeticExpression ae("a+b/c");

    vector<pair<char, double>> vars = {
        {'a', 12.0},
        {'b', 5.0},
        {'c', 2.0}
    };

    EXPECT_NO_THROW(ae.Compute(vars));
}

TEST(ArithmeticExpression, can_compute_unary_minus_at_beginning) {
    ArithmeticExpression ae("-a+b/c");

    vector<pair<char, double>> vars = {
        {'a', 12.0},
        {'b', 6.0},
        {'c', 2.0}
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), -9.0);
}

TEST(ArithmeticExpression, can_compute_unary_minus_in_middle) {
    ArithmeticExpression ae("a+b/(-c)");

    vector<pair<char, double>> vars = {
        {'a', 12.0},
        {'b', 6.0},
        {'c', 2.0}
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), 9.0);
}

TEST(ArithmeticExpression, can_compute_complicated_expression) {
    ArithmeticExpression ae(
        "(a*b+c)-(a/(f-g))-((a+b)*c)"
    );

    vector<pair<char, double>> vars = {
        {'a', 1.0},
        {'b', 2.0},
        {'c', 3.0},
        {'g', 4.0},
        {'f', 5.0}
    };

    EXPECT_DOUBLE_EQ(ae.Compute(vars), -5.0);
}

TEST(ArithmeticExpression, cant_divide_by_zero) {
    ArithmeticExpression ae("a/b");

    vector<pair<char, double>> vars = {
        {'a', 5.0},
        {'b', 0.0}
    };

    EXPECT_ANY_THROW(ae.Compute(vars));
}