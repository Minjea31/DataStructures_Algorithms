#pragma once

#include "PolyList.h"
#include <iostream>
using namespace std;

CPolyList::CPolyList()
{
    head = nullptr;
    last = nullptr;
}

CPolyList::~CPolyList()
{
    NODE* cur = head;
    while (cur != nullptr)
    {
        NODE* temp = cur;
        cur = cur->link;
        delete temp;
    }
    head = nullptr;
    last = nullptr;
}

void CPolyList::AppendTerm(int coef, int expo)
{
    NODE* newNode = new NODE();  // 새 노드 생성
    newNode->coef = coef;
    newNode->expo = expo;
    newNode->link = nullptr;  // 새로운 노드는 끝에 추가되므로 link는 nullptr로 설정

    if (head == nullptr) {  // 리스트가 비어있을 경우
        head = newNode;  // 첫 번째 항으로 추가
        last = newNode;  // last도 새 노드를 가리킴
    }
    else {  // 리스트가 비어있지 않으면
        last->link = newNode;  // 기존 리스트의 마지막에 새 노드를 추가
        last = newNode;  // last를 새 노드를 가리키게 갱신
    }
}

void CPolyList::Print()
{
    NODE* cur = head;
    bool first = true; //첫번째 항인지 여부 확인

    while (cur != nullptr)
    {
        if (!first)
        {
            if (cur->coef > 0)
            {
                cout << " + ";
            }
            else
            {
                cout << ' ';
            }
        }
        else
        {
            first = false;
        }

        // 계수가 1인 경우에는 1을 출력하지 않음
        if (cur->coef == 1)
        {
            if (cur->expo == 0)
            {
                cout << "1";  // 상수항일 때는 1을 출력
            }
            else {
                cout << "x^" << cur->expo;
            }
        }
        // 계수가 -1인 경우에는 -1을 출력하지 않음
        else if (cur->coef == -1) {
            cout << "- x^" << cur->expo;
        }
        // 계수가 1이 아니거나 -1이 아닌 경우에는 계수와 함께 출력
        else
        {
            if (cur->coef >= 0)
            {
                cout << cur->coef << "x^" << cur->expo;
            }
            else
            {
                cout <<"- " << -1 * (cur->coef) << "x^" << cur->expo;
            }
            
        }
        
        cur = cur->link;
    }
    cout << endl;
}

void CPolyList::AddPoly(CPolyList& Q, CPolyList& R)
{
    NODE* p = head;
    NODE* q = Q.head;
    NODE* r = nullptr;
    //A와 Q항이 모두 있는 경우
    while (p != nullptr && q != nullptr)
    {
        if (p->expo > q->expo)
        {
            if (r == nullptr)
            {
                r = new NODE();
                r->coef = p->coef;
                r->expo = p->expo;
                r->link = nullptr;
                R.head = r;
            }
            else
            {
                NODE* newNODE = new NODE();
                newNODE->coef = p->coef;
                newNODE->expo = p->expo;
                newNODE->link = nullptr;
                r->link = newNODE;
                r = newNODE;
            }
            p = p->link;
        }
        else if (p->expo < q->expo)
        {
            if (r == nullptr)
            {
                r = new NODE();
                r->coef = q->coef;
                r->expo = q->expo;
                r->link = nullptr;
                R.head = r;
            }
            else
            {
                NODE* newNODE = new NODE();
                newNODE->coef = q->coef;
                newNODE->expo = q->expo;
                newNODE->link = nullptr;
                r->link = newNODE;
                r = newNODE;
            }
            q = q->link;
        }
        else
        {
            int sum = p->coef + q->coef;
            if (sum != 0)
            {
                if (r == nullptr)
                {
                    r = new NODE();
                    r->coef = sum;
                    r->expo = p->expo;
                    r->link = nullptr;
                    R.head = r;
                }
                else
                {
                    NODE* newNODE = new NODE();
                    newNODE->coef = sum;
                    newNODE->expo = p->expo;
                    newNODE->link = nullptr;
                    r->link = newNODE;
                    r = newNODE;
                }
            }
            p = p->link;
            q = q->link;
        }
    }
    //A항만 남은 경우
    while (p != nullptr)
    {
        NODE* newNODE = new NODE();
        newNODE->coef = p->coef;
        newNODE->expo = p->expo;
        newNODE->link = nullptr;
        r->link = newNODE;
        r = newNODE;
        p = p->link;
    }
    //Q항만 남은 경우
    while (q != nullptr)
    {
        NODE* newNODE = new NODE();
        newNODE->coef = q->coef;
        newNODE->expo = q->expo;
        newNODE->link = nullptr;
        r->link = newNODE;
        r = newNODE;
        q = q->link;
    }
}

void CPolyList::MultiPoly(CPolyList& Q, CPolyList& R)
{
    NODE* curA = this->head;
    NODE* curB = Q.head;

    // 중간에 곱셈 결과를 저장할 임시 리스트
    CPolyList temp;

    while (curA != nullptr)
    {
        while (curB != nullptr)
        {
            int newcoef = curA->coef * curB->coef;
            int newexpo = curA->expo + curB->expo;

            temp.AppendTerm(newcoef, newexpo);

            curB = curB->link;
        }
        curA = curA->link;  // 현재 객체의 다음 항으로 이동
        curB = Q.head;      // Q는 처음부터 다시 순회
    }
    
    NODE* curTemp = temp.head;
    while (curTemp != nullptr)
    {
        int tempCoef = curTemp->coef;
        int tempExpo = curTemp->expo;

        // R에서 같은 지수를 가진 항을 찾아서 합산
        NODE* curR = R.head;
        bool found = false;

        while (curR != nullptr)
        {
            if (curR->expo == tempExpo)  // 같은 지수 항이 있으면
            {
                curR->coef += tempCoef;  // 계수 합산
                found = true;
                break;
            }
            curR = curR->link;
        }

        // 같은 지수가 없다면 새로운 항을 추가
        if (!found)
        {
            R.AppendTerm(tempCoef, tempExpo);
        }

        curTemp = curTemp->link;  // tempResult의 다음 항으로 이동
    }
    
}

void CPolyList::sort()
{
    if (head == nullptr || head->link == nullptr)
    {
        return;
    }
    bool swap = true;
    NODE* cur;
    NODE* prev;
    NODE* next;

    //버블 정렬
    while (swap)
    {
        swap = false;
        cur = head;
        prev = nullptr;

        while (cur != nullptr && cur->link != nullptr)
        {
            next = cur->link;

            if (cur->expo < next->expo)
            {
                if (prev == nullptr)
                {
                    //첫번째 노드일 경우
                    head = next;
                }
                else
                {
                    prev->link = next;
                }
                cur->link = next->link;
                next->link = cur;

                swap = true;
            }
            prev = cur;
            cur = cur->link;
        }
    }
}