#include "postfix_form.h"
#include <iostream>
#include <vector>
#include "stack.h"

static bool IsDigit(char c) {
    return c >= '0' && c <= '9';
}

static bool IsSpace(char c) {
    unsigned char symbol = static_cast<unsigned char>(c);
    return std::isspace(symbol) != 0;
}

void ArithmeticExpression::Parse() {
    std::size_t n = expression.size();
    std::size_t i = 0;
    bool expect_operand = true;
    tokens.reserve(n);

    while (i < n) {
        char c = expression[i];

        if (IsSpace(c)) {
            i++;
            continue;
        }

        if (IsOperand(c)) {
            std::size_t start = i;
            while (i < n && (IsOperand(expression[i]) || IsDigit(expression[i])))
                i++;

            std::string name = expression.substr(start, i - start);
            Operand* variable = new Operand(name);
            tokens.push_back(variable);

            if (std::find(operands.begin(), operands.end(), *variable) == operands.end())
                operands.push_back(*variable);

            expect_operand = false;
        }
        else if (IsDigit(c) || c == '.' || (c == '-' && expect_operand)) {
            std::string number;

            if (c == '-') {
                i++;
                while (i < n && IsSpace(expression[i]))
                    i++;

                if (i == n)
                    throw std::invalid_argument("Missing operand after minus");

                if (!IsDigit(expression[i])) {
                    tokens.push_back(new Operator('-', true));
                    continue;
                }
                number = "-";
            }

            while (i < n && (IsDigit(expression[i]) || expression[i] == '.')) {
                number += expression[i];
                i++;
            }

            tokens.push_back(new Constant(number));
            expect_operand = false;
        }
        else if (IsOperation(c)) {
            tokens.push_back(new Operator(c));
            expect_operand = (c != ')');
            i++;
        }
        else {
            throw std::invalid_argument("Unknown symbol");
        }
    }
}

bool ArithmeticExpression::IsOperation(char c) const {
	return c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')';
}

bool ArithmeticExpression::IsOperand(char c) const {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c == '_');
}

bool ArithmeticExpression::IsValidExp() const {
    int open_brackets = 0;
    bool expect_operand = true;

    for (std::size_t i = 0; i < tokens.size(); i++) {
        const Token* token = tokens[i];
        const Operator* op = dynamic_cast<const Operator*>(token);
        if (op == nullptr) {
            if (!expect_operand)
                return false;
            expect_operand = false;
        }
        else if (op->GetOp() == '(') {
            if (!expect_operand)
                return false;
            open_brackets++;
        }
        else if (op->GetOp() == ')') {
            if (expect_operand || open_brackets == 0)
                return false;
            open_brackets--;
        }
        else if (op->IsUnary()) {
            if (!expect_operand)
                return false;
        }
        else {
            if (expect_operand)
                return false;
            expect_operand = true;
        }

    }
    return (open_brackets == 0) && !expect_operand;
}

void ArithmeticExpression::ToPostfix() {
    Stack<Token*> output(tokens.size());
    Stack<Operator*> operations(tokens.size());

    for (Token* token : tokens) {
        Operator* op = dynamic_cast<Operator*>(token);
        if (op == nullptr)
            output.push(token);
        else if (op->GetOp() == '(' || op->IsUnary())
            operations.push(op);
        else {
            while (!operations.Is_Empty() && operations.top()->GetOp() != '(' &&
                (op->GetOp() == ')' || operations.top()->GetPriority() >= op->GetPriority())) {
                output.push(operations.top());
                operations.pop();
            }
            if (op->GetOp() == ')')
                operations.pop(); 
            else
                operations.push(op);
        }
    }

    while (!operations.Is_Empty()) {
        output.push(operations.top());
        operations.pop();
    }
    while (!output.Is_Empty()) {
        postfix_form.push_back(output.top());
        output.pop();
    }
    std::reverse(postfix_form.begin(), postfix_form.end());
}

ArithmeticExpression::ArithmeticExpression(const std::string& s) : expression(s) {
    Parse();
    if (!IsValidExp())
        throw std::invalid_argument("Invalid expression");
    ToPostfix();
}

const std::vector<Operand>& ArithmeticExpression::GetUniqueOperands(){
    return operands;
}

std::string ArithmeticExpression::GetPostfix() const
{
    std::string result;
    for (const Token* token : postfix_form) {
        if (!result.empty())
            result += ' ';
        result += token->ToString();
    }
    return result;
}

ArithmeticExpression::ArithmeticExpression(const ArithmeticExpression& other):
    expression(other.expression), operands(other.operands)
{
    try {
        tokens.reserve(other.tokens.size());

        for (const Token* token : other.tokens) {
            Token* copy = token->Clone();
            tokens.push_back(copy);
        }

        ToPostfix();
    }
    catch (...) {
        for (Token* token : tokens)
            delete token;

        throw;
    }
}

double ArithmeticExpression::Compute(const std::vector<std::pair<Operand, double>>& values) const
{
    Stack<double> res(postfix_form.size());

    for (const Token* token : postfix_form) {
        if (const Constant* number = dynamic_cast<const Constant*>(token)) {
            res.push(number->GetValue());
        }
        else if (const Operand* var = dynamic_cast<const Operand*>(token)) {
            bool found = false;
            for (const std::pair<Operand, double>& v : values) {
                if (v.first == *var) {
                    res.push(v.second);
                    found = true;
                    break;
                }
            }
            if (!found)
                throw std::invalid_argument("Missing operand value: " + var->GetName());
        }
        else {
            const Operator* op = dynamic_cast<const Operator*>(token);

            if (op == nullptr)
                throw std::invalid_argument("Invalid token");

            double right = res.top();
            res.pop();

            if (op->IsUnary()) {
                res.push(op->Execute(right));
                continue;
            }

            double left = res.top();
            res.pop();

            res.push(op->Execute(left, right));;
        }
    }
    return res.top();
}
