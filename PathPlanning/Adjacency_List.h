#pragma once

#include <iostream>
#include <vector>
using namespace std;

class AdjacencyList
{
private:
    int n; // 정점의 개수
    vector<vector<int>> adj; // 인접 리스트

public:
    AdjacencyList(int vertices);           // 생성자
    void addEdge(int u, int v);            // Edge를 인접 리스트에 추가
    vector<int>& getNeighbors(int u);      // u에 대한 이웃 반환 
    int size();                            // 그래프의 정점 수 반환
};

