#pragma once

#include "PolyList.h"
#include <iostream>
using namespace std;

//생성자
CPolyList::CPolyList()
{
    head = nullptr;
    last = nullptr;
}

//소멸자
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

//노드 추가
void CPolyList::AppendTerm(int coef, int expo)
{
    //노드 추가
    NODE* newNode = new NODE();
    newNode->coef = coef;
    newNode->expo = expo;
    newNode->link = nullptr;

    // 리스트가 비어있을 경우
    if (head == nullptr)
    {
        //첫번째 노드로 추가
        head = newNode;
        last = newNode;
    }
    // 리스트가 비어있지 않으면
    else
    { 
        // 기존 리스트의 마지막에 새 노드를 추가
        last->link = newNode;
        // last를 새 노드를 가리키게 갱신
        last = newNode;
    }
}

//Print 함수 구현부
void CPolyList::Print()
{
    // 모든 노드의 계수가 0인지 확인
    bool allZero = true;
    NODE* temp = head;

    while (temp != nullptr)
    {
        if (temp->coef != 0)
        {
            allZero = false;
            break;
        }
        temp = temp->link;
    }

    if (allZero)
    {
        cout << "0" << endl;
        return;
    }

    NODE* cur = head;

    // 노드가 하나뿐이고 계수가 0이면 "0" 출력
    if (head != nullptr && head->link == nullptr && head->coef == 0)
    {
        cout << "0" << endl;
        return;
    }

    //첫번째 항인지 여부 확인
    bool first = true;

    while (cur != nullptr)
    {
        // 계수가 0이면 이 노드는 출력하지 않고 다음으로 넘어감
        if (cur->coef == 0)
        {
            cur = cur->link;
            continue;
        }

        //첫번째 항이라면 +가 없이 출력이 되야함
        //첫번째 항일경우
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
        //첫번째 항이 아닐경우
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
            //상수가 아닐경우 1을 출력하지 않음
            else
            {
                cout << "x^" << cur->expo;
            }
        }

        // 계수가 -1인 경우에는 - 만 출력
        else if (cur->coef == -1)
        {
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

//AddPoly 구현부
void CPolyList::AddPoly(CPolyList& Q, CPolyList& R)
{
    NODE* p = head;
    NODE* q = Q.head;
    NODE* r = nullptr;
    //P와 Q항이 모두 있는 경우
    while (p != nullptr && q != nullptr)
    {
        //p지수가 더 큰 경우
        if (p->expo > q->expo)
        {
            //R이 비어있다면 첫번째 노드로 추가
            if (r == nullptr)
            {
                r = new NODE();
                r->coef = p->coef;
                r->expo = p->expo;
                r->link = nullptr;
                R.head = r;
            }
            //R이 비어있지 않다면 마지막 노드에 추가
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
        //q지수가 더 큰 경우
        else if (p->expo < q->expo)
        {
            //R이 비어있다면 첫번째 노드로 추가
            if (r == nullptr)
            {
                r = new NODE();
                r->coef = q->coef;
                r->expo = q->expo;
                r->link = nullptr;
                R.head = r;
            }
            //R이 비어있지 않다면 마지막 노드에 추가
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
        //서로 지수가 같은 경우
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
    //P항만 남은 경우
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

//MultiPoly 함수 구현부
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

            //임시리스트에 추가
            temp.AppendTerm(newcoef, newexpo);

            curB = curB->link;
        }
        // 현재 객체의 다음 항으로 이동
        curA = curA->link;
        // Q는 처음부터 다시 순회
        curB = Q.head;   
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
            // 같은 지수 항이 있으면
            if (curR->expo == tempExpo) 
            {
                // 계수를 더함
                curR->coef += tempCoef; 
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
        // tempResult의 다음 항으로 이동
        curTemp = curTemp->link; 
    }
    
}

//sort 함수 구현부
void CPolyList::Sort()
{
    //노드가 없거나 1개 뿐이라면
    if (head == nullptr || head->link == nullptr)
    {
        return;
    }

    bool swap = true;
    NODE* cur;
    NODE* prev;
    NODE* next;

    //버블 정렬로 지수를 기준으로 내림차순 정렬
    while (swap)
    {
        //정렬이 되었을경우 while문을 빠져나와야 하므로
        swap = false;
        cur = head;
        prev = nullptr;

        //현재 노드가 null이 아니고 다음 노드가 있을경우
        while (cur != nullptr && cur->link != nullptr)
        {
            next = cur->link;

            //다음계수가 더 큰 경우
            if (cur->expo < next->expo)
            {
                //첫번째 노드일 경우
                if (prev == nullptr)
                {
                    head = next;
                }
                //첫번째 노드가 아닐 경우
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