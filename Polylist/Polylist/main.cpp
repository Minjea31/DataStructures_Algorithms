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

	if (temp_input.empty())
	{
		cout << "다항식을 입력해야합니다. ";
		exit(1);
	}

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
            cout << "잘못된 문자가 포함되어있거나 또는 정수가 아닙니다." << endl;
            exit(1);
        }
    }

	// 연속된 '^' 기호 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == '^' && input[i + 1] == '^')
		{
			cout << "연속된 '^' 기호가 포함되어 있습니다." << endl;
			exit(1);
		}
	}

	// x 뒤에 숫자가 바로 나오는 경우 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == 'x' && isdigit(input[i + 1]))
		{
			cout << "x 뒤에 숫자가 올 수 없습니다." << endl;
			exit(1);
		}
	}

	// 부호가 연속으로 두 번 나오는 경우 체크 + ^-은 허용
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if ((input[i] == '+' || input[i] == '-') && (input[i + 1] == '+' || input[i + 1] == '-'))
		{
			cout << "부호가 연속으로 두 번 나올 수 없습니다." << endl;
			exit(1);
		}
		// 단, '^-'는 허용 (지수가 음수인 경우)
		if (input[i] == '^' && input[i + 1] == '-')
		{
			continue;
		}
	}

	// 부호가 연속으로 두 번 나오는 경우 체크
	for (int i = 0; i < input.length() - 1; ++i)
	{
		if (input[i] == 'x' && input[i + 1] == 'x')
		{
			cout << "x가 연속으로 두 번 나올 수 없습니다." << endl;
			exit(1);
		}
	}

	int start = 0; //string을 자르기 위한 인자
	
	for (int i = 0; i <= input.length(); ++i)
	{
		char c = input[i];

		int coef = 1;
		int expo = 0;

		if (i != 0 && (i == input.length() || (c == '+' || c == '-') && !(input[i - 1] == '^')))
		{
			string temp = input.substr(start, i - start);

			//-가 붙어있으면 계수는 음수로 봄
			if (temp[0] == '-')
			{
				coef = -1;
				//부호부분 삭제
				temp = temp.substr(1);
			}
			//+가 있을경우 계수는 양수로 봄
			else if (temp[0] == '+')
			{
				//부호부분 삭제
				temp = temp.substr(1);
			}

			//x의 위치를 찾아서 xPosition에 저장
			int xPosition = temp.find('x');

			//find는 null메시지를 npos로 함
			if (xPosition != string::npos)
			{
				//x앞에 숫자가 있을경우 계수로 봄
				if (xPosition > 0)
				{
					coef = coef * stoi(temp.substr(0, xPosition));
				}
				
				//^의 위치를 찾아서 hat에 저장
				int hat = temp.find('^');

				if (hat != string::npos)
				{
					//hat 뒤 모두를 지수로 봄
					expo = stoi(temp.substr(hat + 1));
				}
				else
				{
					//아무것도 없을경우 지수를 1로 봄
					expo = 1;
				}
			}
			//x가 없을경우
			else
			{
				//모두 상수로 봄
				coef = coef * stoi(temp);
				//이때 지수는 0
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
	p1.Sort();

	CPolyList p2;
	inputPoly(p2);
	p2.Sort();

	CPolyList add;
	p1.AddPoly(p2, add);
	add.Sort();
	cout << "덧셈결과 : ";
	add.Print();
	cout << endl;

	CPolyList multi;
	p1.MultiPoly(p2, multi);
	multi.Sort();
	cout << "곱셈결과 : ";
	multi.Print();
	cout << endl;
}