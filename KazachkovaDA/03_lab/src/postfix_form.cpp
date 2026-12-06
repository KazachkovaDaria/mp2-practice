#include "postfix_form.h"
#include <iostream>
#include <vector>

bool ArithmeticExpression::IsOperation(char c) const {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

bool ArithmeticExpression::IsOperand(char c) const {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}