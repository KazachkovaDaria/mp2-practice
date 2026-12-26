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
	std::vector<Operand> operands;

	void Parse();
	bool IsOperation(char) const;
	bool IsOperand(char) const;
	int GetPriority(char) const;
	bool IsValidExp() const;
	void ToPostfix();

public:
	explicit ArithmeticExpression(const std::string&);
	ArithmeticExpression(const ArithmeticExpression&);
	~ArithmeticExpression() { for (Token* token : tokens) delete token; };

	const std::vector<Operand>& GetUniqueOperands();
	std::string& GetPostfix() const;
	double Compute(const std::vector<std::pair<Operand, double>>&) const;

};

#endif