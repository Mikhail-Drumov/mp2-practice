#include "postfix_form.h"

#include <gtest\gtest.h>
#include <algorithm>
#include <map>
#include <set>
#include <string>

TEST(TArithmeticExpression, can_be_created_empty) {
    std::string s = "";
    ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

// incorrect arithmetic expressions
TEST(TArithmeticExpression, incorrect_random_symbols) {
    std::string s = "a$b";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_operand_symbol) {
    std::string s = "k+!";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_starts_with_operation) {
    std::string s = "+a";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, correct_starts_with_unary_minus) {
    std::string s = "-a";
    ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_two_operands_in_a_row) {
    std::string s = "a+B c";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_two_operations_in_a_row) {
    std::string s = "h+-D";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_multiply_after_opening_brace) {
    std::string s = "(*z)";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_divide_after_opening_brace) {
    std::string s = "(/J)";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, correct_unary_minus_after_opening_brace) {
    std::string s = "p+(-q)";
    ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_empty_braces) {
    std::string s = "p+()-(())";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_brace_sequence) {
    std::string s = "q+(W-(r-p)";
    ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

// ------------------------

TEST(TArithmeticExpression, can_create_correct) {
    std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
    ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, can_get_infix) {
    std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
    TArithmeticExpression expr(s);
    ASSERT_EQ(expr.GetInfix(), s);
}

TEST(TArithmeticExpression, can_get_operands1) {
    std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "A", "B", "C", "F", "G", "K" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, can_get_operands2) {
    std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "A", "B", "C", "F", "G" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, can_get_operands3) {
    std::string s = "A+(B-C)*D-F/(G-H)";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "A", "B", "C", "D", "F", "G", "H" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, can_get_operands4) {
    std::string s = "-A+(-B*C)/D";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "A", "B", "C", "D" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, can_get_correct_postfix1) {
    std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
    TArithmeticExpression expr(s);

    std::string result = "A B - A * F G + B A - / - C K - A * B / +";
    ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix2) {
    std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
    TArithmeticExpression expr(s);

    std::string result = "A B * C + A F G - / - A B + C * -";
    ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix3) {
    std::string s = "A+(B-C)*D-F/(G-H)";
    TArithmeticExpression expr(s);

    std::string result = "A B C - D * + F G H - / -";
    ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix4) {
    std::string s = "-A+(-B*C)/D";
    TArithmeticExpression expr(s);

    std::string result = "0 A - 0 B C * - D / +";
    ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_compute_correct_result1) {
    std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "A", 1.0 },{ "B", 2.0 },{ "C", 3.0 },
        { "F", 1.0 },{ "G", 2.0 },{ "K", 1.0 }
    };

    double result = -3.0;
    ASSERT_EQ(expr.Calculate(values), result);
}

TEST(TArithmeticExpression, can_compute_correct_result2) {
    std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "A", 5.0 },{ "B", 4.0 },{ "C", 3.0 },
        { "F", 2.0 },{ "G", 1.0 }
    };

    double result = -9.0;
    ASSERT_EQ(expr.Calculate(values), result);
}

TEST(TArithmeticExpression, can_compute_correct_result3) {
    std::string s = "A+(B-C)*D-F/(G-H)";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "A", 1.0 },{ "B", 2.0 },{ "C", 3.0 },{ "D", 2.0 },
        { "F", 1.0 },{ "G", 2.0 },{ "H", 1.0 }
    };

    double result = -2.0;
    ASSERT_EQ(expr.Calculate(values), result);
}

TEST(TArithmeticExpression, can_compute_correct_result4) {
    std::string s = "-A+(-B*C)/D";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "A", 1.0 },{ "B", -2.0 },{ "C", 3.0 },{ "D", 5.0 }
    };

    double result = 0.2;
    ASSERT_LT(std::abs(expr.Calculate(values) - result), 1e-12);
}

TEST(TArithmeticExpression, throws_when_zero_divison) {
    std::string s = "A+B/(C-D)";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "A", 1.0 },{ "B", -2.0 },{ "C", 3.0 },{ "D", 3.0 }
    };

    ASSERT_ANY_THROW(expr.Calculate(values));
}

// multichar operands

TEST(TArithmeticExpression, multichar_operands_can_be_created) {
    std::string s = "alpha + beta * gamma";
    ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, can_get_multichar_operands) {
    std::string s = "alpha + beta * gamma";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "alpha", "beta", "gamma" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, multichar_operand_names_with_digits) {
    std::string s = "x1 + x2 * y_3";
    TArithmeticExpression expr(s);

    std::set<std::string> expected = { "x1", "x2", "y_3" };
    ASSERT_EQ(expr.GetOperands(), expected);
}

TEST(TArithmeticExpression, multichar_postfix) {
    std::string s = "alpha + beta * gamma";
    TArithmeticExpression expr(s);

    std::string result = "alpha beta gamma * +";
    ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_compute_with_multichar_operands) {
    std::string s = "alpha + beta * gamma";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "alpha", 1.0 },{ "beta", 2.0 },{ "gamma", 3.0 }
    };

    ASSERT_EQ(expr.Calculate(values), 7.0);
}

TEST(TArithmeticExpression, multichar_operands_with_constants) {
    std::string s = "alpha * 2.5 + beta";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "alpha", 2.0 },{ "beta", 1.5 }
    };

    ASSERT_EQ(expr.Calculate(values), 6.5);
}

TEST(TArithmeticExpression, unary_minus_with_multichar_operand) {
    std::string s = "-alpha + beta";
    TArithmeticExpression expr(s);

    std::map<std::string, double> values = {
        { "alpha", 3.0 },{ "beta", 1.0 }
    };

    ASSERT_EQ(expr.Calculate(values), -2.0);
}