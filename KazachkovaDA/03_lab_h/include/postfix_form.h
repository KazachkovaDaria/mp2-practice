#ifndef POSTFIX_FORM_H
#define POSTFIX_FORM_H


#include <string>
#include <vector>
#include "stack.h"
#include <token.h>


class ArithmeticExpression {
	std::string expression;
	std::vector<Token*> postfix_form;
	std::vector<Token*> tokens;

	void Parse();
	bool IsOperation(char) const;
	bool IsOperand(char) const;
	int GetPriority(char) const;
	bool IsValidExp(const std::string&) const;

public:
	explicit ArithmeticExpression(const std::string&);
	ArithmeticExpression(const ArithmeticExpression&);
	~ArithmeticExpression();

	const std::vector<char>& GetUniqueOperands();
	const std::string& GetPostfix();
	double Compute(const std::vector<std::pair<Operand, double>>&) const;

};

#endif