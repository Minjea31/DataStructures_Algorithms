#include <iostream>
#include <string>
#include <cmath>

#include "PolyList.h"
using namespace std;

void inputPoly(CPolyList& A)
{
	string temp_input;
	cout << "다항식을 입력하세요 : ";
	getline(cin, temp_input);

	//공백이 있으면 계속 오류나서 공백을 없애는로직
	string input = "";
	for (int i = 0; i < temp_input.length(); ++i)
	{
		if (temp_input[i] != ' ')
		{  
			input += temp_input[i];
		}
	}
	// x, +, -, ^, 숫자 외의 문자가 있는 경우
	for (int i = 0; i < input.length(); ++i)
	{
        if (input[i] != 'x' && input[i] != '+' && input[i] != '-' && input[i] != '^' && !isdigit(input[i]))
		{
            cout << "잘못된 문자가 포함되어있거나 또는 정수가 아닙니다!" << endl;
            exit(1);  // 프로그램 종료
        }
    }

	// 연속된 '^' 기호 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == '^' && input[i + 1] == '^')
		{
			cout << "연속된 '^' 기호가 포함되어 있습니다!" << endl;
			exit(1);  // 프로그램 종료
		}
	}

	// x 뒤에 숫자가 바로 나오는 경우 체크 (x 다음에 바로 숫자가 오는 경우는 허용하지 않음)
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == 'x' && isdigit(input[i + 1]))
		{
			cout << "x 뒤에 숫자가 올 수 없습니다!" << endl;
			exit(1);  // 프로그램 종료
		}
	}

	// 부호가 연속으로 두 번 나오는 경우 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if ((input[i] == '+' || input[i] == '-') && (input[i + 1] == '+' || input[i + 1] == '-'))
		{
			cout << "부호가 연속으로 두 번 나올 수 없습니다!" << endl;
			exit(1);  // 프로그램 종료
		}
	}

	// 부호가 연속으로 두 번 나오는 경우 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == 'x' && input[i + 1] == 'x')
		{
			cout << "x가 연속으로 두 번 나올 수 없습니다!" << endl;
			exit(1);  // 프로그램 종료
		}
	}

	int start = 0; //string을 자르기 위한 인자
	
	for (int i = 0; i <= input.length(); ++i)
	{
		char c = input[i];

		int coef = 1;
		int expo = 0;

		if (i != 0 && (i == input.length() || c == '+' || c == '-'))
		{
			string temp = input.substr(start, i - start);

			if (temp[0] == '-')
			{
				coef = -1;
				temp = temp.substr(1);
			}
			else if (temp[0] == '+')
			{
				temp = temp.substr(1);
			}

			int xPosition = temp.find('x');

			if (xPosition != string::npos)
			{
				if (xPosition > 0)
				{
					coef = coef * stoi(temp.substr(0, xPosition));
				}

				int hat = temp.find('^');

				if (hat != string::npos)
				{
					expo = stoi(temp.substr(hat + 1));
				}
				else
				{
					expo = 1;
				}
			}
			else
			{
				coef = coef * stoi(temp);
				expo = 0;
			}
			A.AppendTerm(coef, expo);
			start = i;
		}
	}
}


int main()
{
	CPolyList p1;
	inputPoly(p1);
	p1.sort();

	CPolyList p2;
	inputPoly(p2);
	p2.sort();

	CPolyList add;
	p1.AddPoly(p2, add);
	add.sort();
	cout << "덧셈결과 : ";
	add.Print();
	cout << endl;

	CPolyList multi;
	p1.MultiPoly(p2, multi);
	multi.sort();
	cout << "곱셈결과 : ";
	multi.Print();
	cout << endl;
}