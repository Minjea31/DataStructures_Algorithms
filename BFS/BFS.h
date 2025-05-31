#pragma once

#include "Adjacency_List.h"
#include "Queue.h"

#include <iostream>
#include <vector>
#include <climits> 
using namespace std;

class BFS
{
private:
    AdjacencyList& graph; //탐색할 그래프
    vector<int> color; //상태 색깔
    vector<int> dist; //시작점으로부터의 거리
    vector<int> parent; //부모

    enum Color { WHITE = 0, GRAY = 1, BLACK = 2 };


public:
    BFS(AdjacencyList& graph);

    //BFS 동작부
    void BFS_run(int source);

    // 경로 출력
    void printPath(int source, int v);

    //거리를 반환
    int getDistance(int v);
};