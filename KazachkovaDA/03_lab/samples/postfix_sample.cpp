#include <iostream>
#include <string>
#include <vector>
#include "postfix_form.h"

using namespace std;

int main()
{
    try {
        string expression;

        cout << "Enter expression: ";
        getline(cin, expression);

        ArithmeticExpression ae(expression);

        cout << "Infix form: " << expression << endl;
        cout << "Postfix form: " << ae.GetPostfixForm() << endl;

        vector<char> operands = ae.GetUniqueOperands();
        vector<pair<char, double>> values;

        for (int i = 0; i < operands.size(); i++) {
            double value;

            cout << "Enter value of " << operands[i] << ": ";
            cin >> value;

            values.push_back({ operands[i], value });
        }

        double result = ae.Compute(values);

        cout << "Result: " << result << endl;
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}