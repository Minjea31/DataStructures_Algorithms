#include "lcs.h"

#include <iostream>
#include <cctype>
using namespace std;

//소문자로 입력시 대문자로 바꿔주는 로직
void Upper(string& s)
{
	for (int i = 0; i < s.length(); i++)
	{
		s[i] = toupper(s[i]);
	}
}

//A,C,G,T,a,c,g,t 외의 문자 입력시 오류반환 후 종료
void isVal(string& s)
{
	Upper(s);
	for (int i = 0; i < s.length(); i++)
	{
		string ch = s.substr(i, 1);
		if (ch != "A" && ch != "C" && ch != "G" && ch != "T")
		{
			cout << endl <<"유효하지 않은 입력입니다.(A,C,G,T,a,c,g,t만 가능)" << endl;
			exit(0);
		}
	}
}

int main()
{
	string x;
	string y;
	cout << "첫번째 문자열을 입력하시오 : ";
	getline(cin, x);
	isVal(x);

	cout << "두번째 문자열을 입력하시오 : ";
	getline(cin, y);
	isVal(y);

	LCS lcs;
	lcs.LCS_process(x, y);
	return 0;
}