#include "postfix_form.h"
#include <iostream>
#include <vector>
#include "stack.h"

bool ArithmeticExpression::IsOperation(char c) const {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

bool ArithmeticExpression::IsOperand(char c) const {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int ArithmeticExpression::GetPriority(char c) const {
    if (c == '+' || c == '-')
        return 1;

    if (c == '*' || c == '/')
        return 2;

    if (c == '~')
        return 3;

    return 0;
}

bool ArithmeticExpression::IsValidExp(const std::string& s) const {
    int open_brackets = 0;
    bool expect_operand = true;

    for (char c : s)
    {
        if (c == ' ')
            continue;

        if (IsOperand(c)) {
            if (!expect_operand)
                return false;
            expect_operand = false;
        }

        else if (c == '(')
        {
            if (!expect_operand)
                return false;
            open_brackets++;
        }

        else if (c == ')') {
            if (expect_operand || open_brackets == 0)
                return false;
            open_brackets--;
        }
        else if (IsOperation(c))
        {
            if (expect_operand)
            {
                if (c != '-')
                    return false;
            }
            else
                expect_operand = true;
        }
        else
            return false;
    }
    return (open_brackets == 0) && !expect_operand;
}

double ArithmeticExpression::Execute(double left, double right, char operation) const
{
    switch (operation)
    {
    case '+':
        return left + right;

    case '-':
        return left - right;

    case '*':
        return left * right;

    case '/':
        if (right == 0)
            throw std::runtime_error("Division by zero");

        return left / right;

    default:
        throw std::invalid_argument("Unknown operation");
    }
}

ArithmeticExpression::ArithmeticExpression(const std::string& s) : expression(s) {
    if (!(IsValidExp(expression)))
        throw std::exception("Invalid expression");
    GetPostfixForm();
}

const std::vector<char>& ArithmeticExpression::GetUniqueOperands()
{
    if (!operands.empty())
        return operands;

    for (char c : expression)
    {
        if (IsOperand(c))
        {
            bool found = false;

            for (char v : operands)
            {
                if (v == c)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                operands.push_back(c);
        }
    }

    return operands;
}

const std::string& ArithmeticExpression::GetPostfixForm()
{
    if (!postfix_form.empty())
        return postfix_form;

    Stack<char> output(expression.size());
    Stack<char> operations(expression.size());

    bool expect_operand = true;

    for (char c : expression)
    {
        if (c == ' ')
            continue;

        if (IsOperand(c))
        {
            output.push(c);
            expect_operand = false;
        }

        else if (c == '(')
        {
            operations.push(c);
            expect_operand = true;
        }

        else if (c == ')')
        {
            while (!operations.Is_Empty() &&
                operations.top() != '(')
            {
                output.push(operations.top());
                operations.pop();
            }

            operations.pop();
            expect_operand = false;
        }

        else if (c == '-' && expect_operand)
        {
            operations.push('~');
        }

        else if (IsOperation(c))
        {
            while (!operations.Is_Empty() &&
                operations.top() != '(' &&
                GetPriority(operations.top()) >= GetPriority(c))
            {
                output.push(operations.top());
                operations.pop();
            }

            operations.push(c);
            expect_operand = true;
        }
    }

    while (!operations.Is_Empty())
    {
        output.push(operations.top());
        operations.pop();
    }

    while (!output.Is_Empty())
    {
        postfix_form = output.top() + postfix_form;
        output.pop();
    }

    return postfix_form;
}

double ArithmeticExpression::Compute(const std::vector<std::pair<char, double>>& values) const
{
    Stack<double> res(postfix_form.size());

    for (char c : postfix_form)
    {
        if (IsOperand(c))
        {
            bool found = false;

            for (const std::pair<char, double>& v : values)
            {
                if (v.first == c)
                {
                    res.push(v.second);
                    found = true;
                    break;
                }
            }

            if (!found)
                throw std::exception("Missing operand value");
        }

        else if (c == '~')
        {
            double x = res.top();
            res.pop();

            res.push(-x);
        }

        else if (IsOperation(c))
        {
            double right = res.top();
            res.pop();

            double left = res.top();
            res.pop();

            res.push(Execute(left, right, c));
        }
    }

    double result = res.top();
    res.pop();

    if (!res.Is_Empty())
        throw std::exception("Incorrect postfix expression");

    return result;
}
