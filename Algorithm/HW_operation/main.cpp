#include <iostream>
#include <string>
#include "stack.h"
using namespace std;

int main()
{
	string expr;
	cout << "수식 입력: ";
	getline(cin, expr);

	Stack<string> post(expr.length());
	string postfix = InfixToPostfix(expr, post);

	cout << postfix << endl;

	Stack<string> eval(postfix.length());
	float result = Evaluate(postfix, eval);

	cout << "result : " << result;
	return 0;
}