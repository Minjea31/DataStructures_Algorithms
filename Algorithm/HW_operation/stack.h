#pragma once

#include <iostream>
#include <string>
using namespace std;

#define DefaultSize 100

template <class KeyType>
class Stack
{
private:
	KeyType* stack;
	int MaxSize;
	int top;

public:
	Stack(int MaxStackSize = DefaultSize);
	~Stack();
	bool IsFull();
	bool IsEmpty();
	void Push(const KeyType& item);
	KeyType* Pop(KeyType&);
};


string InfixToPostfix(string& expr, Stack<string>& stack);

float Evaluate(string postfixExpr, Stack<string>& stack);

