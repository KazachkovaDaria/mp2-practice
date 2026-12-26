#include <iostream>
#include <string>
#include <vector>
#include "postfix_form.h"

using namespace std;

int main()
{
    string expression;

    cout << "Enter expression: ";
    getline(cin, expression);

    ArithmeticExpression ae(expression);

    cout << "Postfix form: " << ae.GetPostfix() << endl;

    vector<Operand> operands = ae.GetUniqueOperands();
    vector<pair<Operand, double>> values;

    for (const Operand& operand : operands)
    {
        double value;

        cout << operand.GetName() << " = ";
        cin >> value;

        values.push_back({ operand, value });
    }

     double result = ae.Compute(values);

     cout << "Result: " << result << endl;

    return 0;
}