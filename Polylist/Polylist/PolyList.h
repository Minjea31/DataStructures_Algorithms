#pragma once
#include <iostream>
using namespace std;

//구조체 NODE 선언
struct NODE
{
	int coef;
	int expo;
	NODE* link;
};

//CPolyList 선언부
class CPolyList
{
protected:
	NODE* head;
	NODE* last;

public:
	CPolyList();
	~CPolyList();
	void AppendTerm(int coef, int expo);
	void Print();
	void AddPoly(CPolyList& Q, CPolyList& R);
	void MultiPoly(CPolyList& Q, CPolyList& R);
	void Sort();
};