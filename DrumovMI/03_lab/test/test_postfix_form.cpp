#include "postfix_form.h"

#include <gtest\gtest.h>

TEST(TArithmeticExpression, can_be_created) {
	std::string s = "";
	ASSERT_NO_THROW(TArithmeticExpression expr(s));
}

// incorrect arithmetic expressions
TEST(TArithmeticExpression, incorrect_random_symbols) {
	std::string s = "__gcd";
	ASSERT_ANY_THROW(TArithmeticExpression expr(s));
}

TEST(TArithmeticExpression, incorrect_operand_symbol) {
	std::string s = "k+_";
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
	std::string s = "a+Bc";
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

TEST(TArithmeticExpression, incorrect_operation_in_end) {
	std::string s = "p+q-";
	ASSERT_ANY_THROW(TArithmeticExpression expr(s));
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

	std::map<char, double> operands = {
		{ 'A', 0.0 },{ 'B', 0.0 },{ 'C', 0.0 },
		{ 'F', 0.0 },{ 'G', 0.0 },{ 'K', 0.0 }
	};
	ASSERT_EQ(expr.GetOperands(), operands);
}

TEST(TArithmeticExpression, can_get_operands2) {
	std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
	TArithmeticExpression expr(s);

	std::map<char, double> operands = {
		{ 'A', 0.0 },{ 'B', 0.0 },{ 'C', 0.0 },
		{ 'F', 0.0 },{ 'G', 0.0 }
	};

	ASSERT_EQ(expr.GetOperands(), operands);
}

TEST(TArithmeticExpression, can_get_operands3) {
	std::string s = "A+(B-C)*D-F/(G-H)";
	TArithmeticExpression expr(s);

	std::map<char, double> operands = {
		{ 'A', 0.0 },{ 'B', 0.0 },{ 'C', 0.0 },{ 'D', 0.0 },
		{ 'F', 0.0 },{ 'G', 0.0 },{ 'H', 0.0 }
	};

	ASSERT_EQ(expr.GetOperands(), operands);
}

TEST(TArithmeticExpression, can_get_operands4) {
	std::string s = "-A+(-B*C)/D";
	TArithmeticExpression expr(s);

	std::map<char, double> operands = {
		{ 'A', 0.0 },{ 'B', 0.0 },{ 'C', 0.0 },{ 'D', 0.0 }
	};

	ASSERT_EQ(expr.GetOperands(), operands);
}

TEST(TArithmeticExpression, can_get_correct_postfix1) {
	std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
	TArithmeticExpression expr(s);
	
	std::string result = "AB-A*FG+BA-/-CK-A*B/+";
	ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix2) {
	std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
	TArithmeticExpression expr(s);

	std::string result = "AB*C+AFG-/-AB+C*-";
	ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix3) {
	std::string s = "A+(B-C)*D-F/(G-H)";
	TArithmeticExpression expr(s);

	std::string result = "ABC-D*+FGH-/-";
	ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_get_correct_postfix4) {
	std::string s = "-A+(-B*C)/D";
	TArithmeticExpression expr(s);

	std::string result = "0A-0BC*-D/+";
	ASSERT_EQ(expr.GetPostfix(), result);
}

TEST(TArithmeticExpression, can_compute_correct_result1) {
	std::string s = "((A - B) * A - (F + G) / (B - A)) + (C - K) * A / B";
	TArithmeticExpression expr(s);

	std::map<char, double> values = {
		{'A', 1.0}, {'B', 2.0}, {'C', 3.0},
		{'F', 1.0}, {'G', 2.0}, {'K', 1.0}
	};

	double result = -3.0;
	ASSERT_EQ(expr.Calculate(values), result);
}

TEST(TArithmeticExpression, can_compute_correct_result2) {
	std::string s = "(A*B+C)-A/(F-G)-(A+B)*C";
	TArithmeticExpression expr(s);

	std::map<char, double> values = {
		{ 'A', 5.0 },{ 'B', 4.0 },{ 'C', 3.0 },
		{ 'F', 2.0 },{ 'G', 1.0 }
	};

	double result = -9.0;
	ASSERT_EQ(expr.Calculate(values), result);
}

TEST(TArithmeticExpression, can_compute_correct_result3) {
	std::string s = "A+(B-C)*D-F/(G-H)";
	TArithmeticExpression expr(s);

	std::map<char, double> values = {
		{ 'A', 1.0 },{ 'B', 2.0 },{ 'C', 3.0 },{ 'D', 2.0 },
		{ 'F', 1.0 },{ 'G', 2.0 },{ 'H', 1.0 }
	};

	double result = -2.0;
	ASSERT_EQ(expr.Calculate(values), result);
}


TEST(TArithmeticExpression, can_compute_correct_result4) {
	std::string s = "-A+(-B*C)/D";
	TArithmeticExpression expr(s);

	std::map<char, double> values = {
		{ 'A', 1.0 },{ 'B', -2.0 },{ 'C', 3.0 },{ 'D', 5.0 }
	};

	double result = 0.2;
	ASSERT_LT(abs(expr.Calculate(values) - result), 1e-12);
}

TEST(TArithmeticExpression, throws_when_zero_divison) {
	std::string s = "A+B/(C-D)";
	TArithmeticExpression expr(s);

	std::map<char, double> values = {
		{ 'A', 1.0 },{ 'B', -2.0 },{ 'C', 3.0 },{ 'D', 3.0 }
	};

	ASSERT_ANY_THROW(expr.Calculate(values));
}