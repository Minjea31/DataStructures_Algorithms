#include "Adjacency_List.h"
using namespace std;

// 생성자
AdjacencyList::AdjacencyList(int vertices)
{
    // 정점의 갯수를 저장
    n = vertices;
    // 인덱스를 바로 사용할 수 있도록 +1 추가
    adj.resize(vertices + 1);
}

// edge 추가
void AdjacencyList::addEdge(int u, int v)
{
    // (u,v)의 쌍이 유효한지 검사 후 인접 리스트에 추가
    if (u >= 1 && u <= n && v >= 1 && v <= n)
        adj[u].push_back(v);
}

// 이웃 반환
vector<int>& AdjacencyList::getNeighbors(int u)
{
    return adj[u];
}

// 정점 수 반환
int AdjacencyList::size()
{
    return n;
}


