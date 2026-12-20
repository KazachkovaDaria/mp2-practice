#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
	Operand, Operator, Constant
};

class Token {
	TokenType type;
protected:
	explicit Token(TokenType t): type(t){}
	Token(const Token&);
	Token& operator=(const Token&);
public:
	virtual ~Token();
	TokenType GetType() const;
	virtual std::string ToString() const = 0;
	virtual Token* Clone() const = 0;
};

class Operand : public Token {
private:
	std::string name;
	static bool IsLetter(char c);
public:
	explicit Operand(const std::string& s);

	const std::string& GetName() const;
	bool operator==(const Operand& other) const;
	bool operator!=(const Operand& other) const;

	std::string ToString() const override;
	Token* Clone() const override;
};

class Operator : public Token {
private:
	char op;
	int priority;

public:
	explicit Operator(char c);

	char GetOp() const;
	int GetPriority() const;

	double Execute(double a, double b) const;

	std::string ToString() const override;
	Token* Clone() const override;
};

class Constant : public Token {
private:
	std::string number;
	double value;

public:
	explicit Constant(const std::string& s);

	double GetValue() const;
	std::string ToString() const override;
	Token* Clone() const override;
};

#endif