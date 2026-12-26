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
	Token(const Token& t) : type(t.type) {};
	Token& operator=(const Token& t) {
		type = t.type;
		return *this;
	}
public:
	virtual ~Token() {};
	TokenType GetType() const {
		return type;
	}
	virtual std::string ToString() const = 0;
	virtual Token* Clone() const = 0;
};

class Operand : public Token {
private:
	std::string name;
	static bool IsLetter(char c) {
		return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
	};
public:
	explicit Operand(const std::string& s) : Token(TokenType::Operand), name(s) {
		if (name.empty() || (!IsLetter(name[0]) && name[0] != '_'))
			throw std::exception("Invalid variable name");
		for (char c : name) {
			if (!IsLetter(c) && c != '_' && !(c >= '0' && c <= '9'))
				throw std::exception("Invalid variable name");
		}
	}

	const std::string& GetName() const {
		return name;
	}
	
	bool operator==(const Operand& op) const {
		return name == op.name;
	}
	bool operator!=(const Operand& op) const {
		return !(*this == op);
	}

	std::string ToString() const override {
		return name;
	}

	Token* Clone() const override {
		return new Operand(*this);
	}
};

class Operator : public Token {
private:
	char op;
	int priority;
	bool unary;

public:
	explicit Operator(char c, bool is_unary = false) : Token(TokenType::Operator), op(c), unary(is_unary) {
		if (unary) {
			if (op != '-')
				throw std::exception("Unknown unary operator");

			priority = 4;
		}
		else if (op == '(' || op == ')')
			priority = 1;
		else if (op == '+' || op == '-')
			priority = 2;
		else if (op == '*' || op == '/')
			priority = 3;
		else
			throw std::exception("Unknown operator");
	}

	char GetOp() const {
		return op;
	}

	int GetPriority() const {
		return priority;
	}

	double Execute(double value) const {
		if (!unary)
			throw std::exception("Expected a unary operator");

		return -value;
	}

	double Execute(double left, double right) const{
		if (unary)
			throw std::exception("Unary minus takes one operand");
		switch (op)
		{
		case '+':
			return left + right;

		case '-':
			return left - right;

		case '*':
			return left * right;

		case '/':
			if (right == 0)
				throw std::exception("Division by zero");

			return left / right;

		default:
			throw std::exception("Unknown operation");
		}
	}

	std::string ToString() const override {
		if (unary)
			return "u-";
		return std::string(1, op);
	}

	Token* Clone() const override {
		return new Operator(*this);
	}

	bool IsUnary() const {
		return unary;
	}

};

class Constant : public Token {
private:
	std::string number;
	double value;

public:
	explicit Constant(const std::string& s) : Token(TokenType::Constant), number(s), value(0.0){
		std::size_t start;

		if (!s.empty() && s[0] == '-')
			start = 1;
		else
			start = 0;
		if (start == s.size() || s[start] == '.' || s.back() == '.')
			throw std::exception("Invalid constant");
		bool hasPoint = false;
		for (std::size_t i = start; i < s.size(); ++i) {
			if (s[i] == '.' && !hasPoint)
				hasPoint = true;
			else if (s[i] < '0' || s[i] > '9')
				throw std::exception("Invalid constant");

		}
		value = std::stod(s);
	}

	double GetValue() const {
		return value;
	}

	std::string ToString() const override {
		return number;
	}

	Token* Clone() const override {
		return new Constant(*this);
	}
};

#endif