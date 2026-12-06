#ifndef POSTFIX_FORM_H
#define POSTFIX_FORM_H


#include <string>
#include <vector>
#include "stack.h"


class ArithmeticExpression {
	std::string expression;
	std::string postfix_form;
	std::vector<char>operands;

	bool IsOperation(char) const;
	bool IsOperand(char) const;
	int GetPriority(char) const;
	bool IsValidExp(const std::string&) const;
	double Execute(double, double, char) const;

public:
	ArithmeticExpression(const std::string&);
	const std::string& GetPostfixForm() const;
	const std::vector<char>& GetUniqueOperands();
	double Compute(const std::vector<std::pair<char, double>>&) const;

};

#endif