#pragma once

#include "stack.h"
#include <iostream>
using namespace std;

template <class KeyType>
Stack<KeyType>::Stack(int MaxStackSize) : MaxSize(MaxStackSize)
{
	stack = new KeyType[MaxSize];
	top = -1;
}

template <class KeyType>
Stack<KeyType>::~Stack()
{
	delete[] stack;
}

template <class KeyType>
bool Stack<KeyType>::IsFull()
{
	if (top == MaxSize - 1)
		return true;
	else
		return false;
}

template <class KeyType>
bool Stack<KeyType>::IsEmpty()
{
	if (top == -1)
		return true;
	else
		return false;
}

template <class KeyType>
void Stack<KeyType>::Push(const KeyType& x)
{
	if (IsFull())
		cout << "Stack이 차있습니다." << endl;
	else
		stack[++top] = x;
}

template <class KeyType>
KeyType* Stack<KeyType>::Pop(KeyType& x)
{
	if (IsEmpty())
	{
		cout << "stack이 비어있습니다" << endl;
		return 0;
	}
	else
	{
		x = stack[top--];
		return &x;
	}
}

//####################################################
//####################################################


//숫자인지
bool IsDigit(string c)
{
	if (c >= "0" && c <= "9" || c == ".")
	{
		return true;
	}
	else
		return false;
}

//연산자인지
bool IsOper(string c)
{
	if (c == "+" || c == "-" || c == "*" || c == "/")
	{
		return true;
	}
	else
		return false;
}

//우선순위
int preceed(string op)
{
	if (op == "+" || op == "-")
		return 1;
	if (op == "*" || op == "/")
		return 2;
}

//괄호 체크
bool Check(string expr)
{
	int count = 0;

	for (int i = 0; i < expr.length(); i++)
	{
		char c = expr[i];
		if (c == '(')
			count++;
		else if (c == ')')
			count--;
	}

	if (count == 0)
	{
		return true;
	}
	else
	{
		cout << "괄호 누락/초과 오류";
		exit(1);
		return false;
	}
}

//중위표기법 -> 후위 표기법
string InfixToPostfix(string& math, Stack<string>& stack)
{
	bool isMinus = true;

	string number = "";
	string postfix = "";

	//괄호 체크
	if (!Check(math))
		return "";

	for (int i = 0; i < math.length(); i++)
	{
		string c = math.substr(i, 1);

		//공백을 만난 상황
		if (c == " ")
			continue;

		if (c == "-" && isMinus)
		{
			number += c;
			continue;
		}

		//숫자 or 소수점 만난상황
		if (IsDigit(c))
		{
			number += c;
			isMinus = false;
		}

		//숫자가 아닌걸 만난 상황 ( ( or ) or oper )
		else
		{
			if (number != "")
			{
				postfix += number;
				postfix += ' ';
				number = "";
			}

			//괄호
			if (c == "(")
			{
				stack.Push(c);
				isMinus = true;
			}
			else if (c == ")")
			{
				while (!stack.IsEmpty())
				{
					string in_stack;
					stack.Pop(in_stack);

					if (in_stack == "(")
						break;
					postfix += in_stack;
					postfix += ' ';
				}
				isMinus = false;
			}

			//연산자
			else if (IsOper(c))
			{
				while (!stack.IsEmpty())
				{
					string in_stack;
					stack.Pop(in_stack);

					if (in_stack == "(" || preceed(in_stack) < preceed(c))
					{
						stack.Push(in_stack);
						break;
					}
					else
					{
						postfix += in_stack;
						postfix += ' ';
					}
				}
				stack.Push(c);
				isMinus = true;
			}
			else
			{
				cout << "연산자 오류 : " << c << endl;
				exit(1);
				return "";
			}
		}
	}

	if (number != "")
	{
		postfix += number;
		postfix += " ";
	}

	while (!stack.IsEmpty())
	{
		string pop;
		stack.Pop(pop);
		if (pop != "(")
		{
			postfix += pop;
			postfix += ' ';

		}
	}
	cout << endl;
	return postfix;
}

//계산
float Evaluate(string postfix, Stack<string>& stack)
{
	string digit = "";

	for (int i = 0; i < postfix.length(); i++)
	{
		string c = postfix.substr(i, 1);

		if (c == "-" && i + 1 < postfix.length())
		{
			string next = postfix.substr(i + 1, 1);
			if (IsDigit(next))
			{
				digit += c;
				continue;
			}
		}

		if (IsDigit(c))
		{
			digit += c;
		}
		else if (c == " ")
		{
			if (digit != "")
			{
				stack.Push(digit);
				digit = "";
			}
		}
		else if (IsOper(c))
		{
			string b_temp, a_temp;
			stack.Pop(b_temp);
			stack.Pop(a_temp);

			float b = stof(b_temp);
			float a = stof(a_temp);

			float result = 0;

			if (c == "+") result = a + b;
			else if (c == "-") result = a - b;
			else if (c == "*") result = a * b;
			else if (c == "/")
			{
				if (b == 0)
				{
					cout << "오류: 0으로 나눌 수 없습니다." << endl;
					return 0;
				}
				result = a / b;
			}
			stack.Push(to_string(result));
		}
	}

	if (digit != "")
		stack.Push(digit);

	string result;
	stack.Pop(result);
	return stof(result);
}



template class Stack<string>;