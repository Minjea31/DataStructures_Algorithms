#pragma once
#include <iostream>
#include <string>
using namespace std;

class LCS
{
protected:
	int** cost;
	int** pointer;
	int row;
	int column;

public:
	//생성자
	LCS();
	//소멸자
	~LCS();

	// LCS 행렬 생성
	void LCS_Length(string& x, string& Y);
	//LCS 문자열 저장
	string Print_LCS(string& x, int i, int j);
	//LCS 정보 출력
	void LCS_process(string& x, string& y);
};


