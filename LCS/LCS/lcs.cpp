#include "lcs.h"

#include <iostream>
using namespace std;

//생성자
LCS::LCS()
{
	cost = nullptr;
	pointer = nullptr;
	row = 0;
	column = 0;
}

//소멸자
LCS::~LCS()
{
	for (int i = 0; i < row; ++i)
	{
		//cost[i]마다 동적할당을 했기때문
		delete[] cost[i];
		delete[] pointer[i];
	}
	delete[] cost;
	delete[] pointer;
}

// 0 = ↖, 1 = ↑, 2 = ←, -1 = 방향 없음
void LCS::LCS_Length(string& x, string& y)
{
	row = x.size() + 1;
	column = y.size() + 1;

	cost = new int* [row];
	pointer = new int* [row];
	for (int i = 0; i < row; ++i)
	{
		cost[i] = new int[column]();
		pointer[i] = new int[column]();
	}

	for (int i = 0; i < row; i++) {
		cost[i][0] = 0;
		pointer[i][0] = -1;
	}
	for (int j = 0; j < column; j++) {
		cost[0][j] = 0;
		pointer[0][j] = -1;
	}
	//cost는 행/열의 0번째가 0으로 차있기 때문에 스케일이 다름
	for (int i = 1; i < row; i++)
	{
		for (int j = 1; j < column; j++)
		{
			//같을 경우
			if (x[i - 1] == y[j - 1])
			{
				cost[i][j] = cost[i - 1][j - 1] + 1;
				// 0 = ↖
				pointer[i][j] = 0;
			}
			//위의 cost가 왼쪽의 cost 보다 크거나 같으면
			else if (cost[i - 1][j] >= cost[i][j - 1])
			{
				cost[i][j] = cost[i - 1][j];
				// 1 = ↑
				pointer[i][j] = 1;
			}
			//위의 cost가 왼쪽의 cost 보다 작으면
			else
			{
				cost[i][j] = cost[i][j - 1];
				// 2 = ←
				pointer[i][j] = 2;
			}
		}
	}
}

string LCS::Print_LCS(string& x, int i, int j)
{
	//i or j가 0인것은 탐색이 끝났다는 의미
	if (i == 0 || j == 0)
		return "";
	//pointer = 0이면 대각선으로 이동
	if (pointer[i][j] == 0)
	{
		return Print_LCS(x, i - 1, j - 1) + x[i - 1];
	}
	//pointer = 1이면 위로 이동
	else if (pointer[i][j] == 1)
	{
		return Print_LCS(x, i - 1, j);
	}
	//pointer = 2이면 왼쪽으로 이동
	else
	{
		return Print_LCS(x, i, j - 1);
	}
}

//LCS 정보 출력
void LCS::LCS_process(string& x, string& y)
{
	LCS_Length(x, y);
	string lcs = Print_LCS(x, x.size(), y.size());

	cout << "LCS 길이 : " << lcs.length() << endl;
	if (lcs.empty())
	{
		cout << "LCS : null(없습니다)";
	}
	else
	{
		cout << "LCS : " << lcs << endl;
	}
}